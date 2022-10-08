; extern "C" proc sha256schedule_common(const byte * xor_area, byte * schedule);
EXTERN sha256schedule_common: PROC
; extern "C" proc sha256rnds2_common(byte * xmm1, const byte * xmm2, const byte * xmm0);
EXTERN sha256rnds2_common: PROC

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; extern "C" proc sha2m_hash_common(const byte * message, const uint length, byte * hash);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC sha2m_hash_common
	sha2m_hash_common PROC

		; save non-volatile registers
		push r12
		push r13
		push r14
		push r15
		push rbx
		push rsi
		push rdi

		; save rbp and rsp
		push rbp
		mov rbp, rsp

		; allocate variables on the stack:

		; [r12 + state_offset] - "byte state[12 * 16]"
		state_offset                EQU 0
		state_length                EQU 12 * 16

		; [r12 + schedule_offset] - "byte schedule[256]"
		schedule_offset             EQU state_offset + state_length
		schedule_length             EQU 256

		; [r12 + xmm_zero_offset] - "byte xmm_zero[16]"
		xmm_zero_offset             EQU schedule_offset + schedule_length
		xmm_zero_length             EQU 16

		; [r12 + message_argument_offset] - "const byte * message"
		message_argument_offset     EQU xmm_zero_offset + xmm_zero_length
		message_argument_length     EQU 8

		; [r12 + length_argument_offset] - "const uint length"
		length_argument_offset      EQU message_argument_offset + message_argument_length
		length_argument_length      EQU 8

		; [r12 + hash_argument_offset] - "byte * hash"
		hash_argument_offset        EQU length_argument_offset + length_argument_length
		hash_argument_length        EQU 8

		; total length of variables on the stack
		total_length EQU hash_argument_offset + hash_argument_length

		; allocate space
		sub rsp, total_length
		; align rsp to 16 bytes boundary
		and rsp, not 15

				; r12 - assign for stack variables pointer
				stack_variables TEXTEQU <r12>
				; at the same time it is pointer to state
				state TEXTEQU <r12>
				; at the same time it is pointer to equivalent of xmm1
				equivalent_xmm1 TEXTEQU <r12>

		; stack_variables = state = pointer to stack variables area
		mov stack_variables, rsp

				; r13 - assign for equivalent of xmm2
				equivalent_xmm2 TEXTEQU <r13>

		; equivalent_xmm2 = state + 16
		mov equivalent_xmm2, state
		add equivalent_xmm2, 16

		; message_argument = message
		mov qword ptr [stack_variables + message_argument_offset], rcx
		; length_argument = length
		mov qword ptr [stack_variables + length_argument_offset], rdx
		; hash_argument = hash
		mov qword ptr [stack_variables + hash_argument_offset], r8

		; memset(state, 0, sizeof(state));

		; rdi = state
		mov rdi, state
		; rax = filler (zero)
		xor rax, rax
		; rcx = count of quadwords to fill
		mov rcx, state_length / 8
		rep stosq

		; *(uint64 *)xmm12 = (uint64)(length * 8);
		mov rax, qword ptr [stack_variables + length_argument_offset]
		mov rcx, rax
		shl rcx, 3
		mov qword ptr [state + 11 * 16], rcx

				; r14d - assign for lfsr
				lfsr TEXTEQU <r14d>

		; uint32 lfsr = 0x00000001;
		mov lfsr, 00000001h

				; r15 - assign for chunk_count
				chunk_count TEXTEQU <r15>

		; chunk_count = length / 64
		mov chunk_count, rax
		shr chunk_count, 6
		; if(length % 64) chunk_count++
		test rax, 000000000000003Fh
		jz continue0

			; chunk_count++
			inc chunk_count

	continue0:

	;**************************** chunk cycle *****************************************

		; if(chunk_count == 0) goto compress - no chunks processing
		test chunk_count, chunk_count
		jz compress

				; rbx - assign for chunk_index
				chunk_index TEXTEQU <rbx>

		; chunk_index = 0
		xor chunk_index, chunk_index

	chunk_cycle:

					; rdx - assign for "chunk_index * 64"
					chunk_index_mul_64 TEXTEQU <rdx>

			; chunk_index_mul_64 = chunk_index * 64
			mov chunk_index_mul_64, chunk_index
			shl chunk_index_mul_64, 6

					; r8 - assign for "byte * chunk"
					chunk TEXTEQU <r8>

			; chunk = message + chunk_index * 64
			mov chunk, qword ptr [stack_variables + message_argument_offset]
			add chunk, chunk_index_mul_64

					; r9 - assign for chunk_length
					chunk_length TEXTEQU <r9>

			; if(chunk_index == chunk_count - 1) chunk_length = length - chunk_index * 64
			; else chunk_length = 64

			; rax = chunk_count - 1
			mov rax, chunk_count
			dec rax

			; if(chunk_index == chunk_count - 1)
			cmp chunk_index, rax
			je last

				; else - non-last, chunk_length = 64
				mov chunk_length, 64
				jmp continue2

	last:

				; chunk_length = length - chunk_index * 64
				mov chunk_length, qword ptr [stack_variables + length_argument_offset]
				sub chunk_length, chunk_index_mul_64

						chunk_index_mul_64 TEXTEQU <undef>

	continue2:

			; XOR chunk to state

					; r10 - assign for eights
					eights TEXTEQU <r10>

			; eights = chunk_length / sizeof(uint64)
			mov eights, chunk_length
			shr eights, 3

		;******************************* eights loop ***************************************

			; if(eights == 0) goto continue4 - jump over eights loop
			test eights, eights
			jz continue4

			; for(uint index = 0; index < eights; index++) *((uint64 *)state + index) ^= *((uint64 *)chunk + index);

			; rcx (loop_counter) = eights
			mov rcx, eights

	eights_loop:

				; rax = *((uint64 *)chunk + index)
				mov rax, qword ptr [chunk + rcx * 8 - 8]
				; *((uint64 *)state + index) ^= rax
				xor qword ptr [state + rcx * 8 - 8], rax

				loop eights_loop

		;**************************** eights loop - end ************************************

	continue4:

					; r10 - reassign for eights_length: "eights * sizeof(uint64)"
					eights TEXTEQU <undef>
					eights_length TEXTEQU <r10>

			; eights_length = eights * sizeof(uint64)
			shl eights_length, 3

					; r9 - reassign for residue_length
					chunk_length TEXTEQU <undef>
					residue_length TEXTEQU <r9>

			; residue_length = chunk_length - eights_length
			sub residue_length, eights_length

		;******************************* residue loop ***************************************

			; if(residue_length == 0) goto continue5 - jump over residue loop
			test residue_length, residue_length
			jz continue5

			; for(uint index = 0; index < residue; index++) *(state + eights * sizeof(uint64) + index) ^= *(chunk + eights * sizeof(uint64) + index);

					; r11 - assign for state_residue_pointer
					state_residue_pointer TEXTEQU <r11>

			; state_residue_pointer = state + eights_length
			mov state_residue_pointer, state
			add state_residue_pointer, eights_length

					; r8 - reassign for chunk_residue_pointer
					chunk TEXTEQU <undef>
					chunk_residue_pointer TEXTEQU <r8>

			; chunk_residue_pointer = chunk + eights_length
			add chunk_residue_pointer, eights_length

			; rcx (loop_counter) = residue_length
			mov rcx, residue_length

	residue_loop:

				; al = *(chunk + eights * sizeof(uint64) + index)
				mov al, byte ptr [chunk_residue_pointer + rcx - 1]
				; *(state + eights * sizeof(uint64) + index) ^= al
				xor byte ptr [state_residue_pointer + rcx - 1], al

				loop residue_loop

						chunk_residue_pointer TEXTEQU <undef>
						residue_length TEXTEQU <undef>
						eights_length TEXTEQU <undef>
						state_residue_pointer TEXTEQU <undef>

		;**************************** residue loop - end ************************************

	continue5:

			; first_parameter = state
			mov rcx, state
			; second_parameter = schedule
			mov rdx, stack_variables
			add rdx, schedule_offset
			; sha256schedule_common(state, schedule);
			call sha256schedule_common

		;********************************* rounds ********************************************

			; round_keys - index of first round key: 0,2,4...62
			; destination_1_xmm  }
			; source_1_xmm       }  xmm's of permutations
			; destination_2_xmm  }
			; source_2_xmm       }
			round MACRO round_keys:REQ, destination_1_xmm:REQ, source_1_xmm:REQ, destination_2_xmm:REQ, source_2_xmm:REQ

				; first_argument = pointer to equivalent of xmm
				IF destination_1_xmm eq 1
					mov rcx, equivalent_xmm1
				ELSEIF destination_1_xmm eq 2
					mov rcx, equivalent_xmm2
				ELSE
					mov rcx, state
					add rcx, (destination_1_xmm - 1) * 16
				ENDIF

				; second_argument = pointer to equivalent of xmm
				IF source_1_xmm eq 1
					mov rdx, equivalent_xmm1
				ELSEIF source_1_xmm eq 2
					mov rdx, equivalent_xmm2
				ELSE
					mov rdx, state
					add rdx, (source_1_xmm - 1) * 16
				ENDIF

				; third_argument = schedule + round_keys * 4
				mov r8, stack_variables
				add r8, schedule_offset + round_keys * 4

				; sha256rnds2_common(byte * destination_1_xmm, const byte * source_1_xmm, const byte * xmm0)
				call sha256rnds2_common

				; first_argument = pointer to equivalent of xmm
				IF destination_2_xmm eq 1
					mov rcx, equivalent_xmm1
				ELSEIF destination_2_xmm eq 2
					mov rcx, equivalent_xmm2
				ELSE
					mov rcx, state
					add rcx, (destination_2_xmm - 1) * 16
				ENDIF

				; second_argument = pointer to equivalent of xmm
				IF source_2_xmm eq 1
					mov rdx, equivalent_xmm1
				ELSEIF source_2_xmm eq 2
					mov rdx, equivalent_xmm2
				ELSE
					mov rdx, state
					add rdx, (source_2_xmm - 1) * 16
				ENDIF

				; third_argument = schedule + round_keys * 4
				mov r8, stack_variables
				add r8, schedule_offset + round_keys * 4

				; sha256rnds2_common(byte * destination_2_xmm, const byte * source_2_xmm, const byte * xmm0)
				call sha256rnds2_common
			ENDM

			following_lfsr MACRO number:REQ

					label_more TEXTEQU @CatStr(<label_more_>, number)
					label_end TEXTEQU @CatStr(<label_end_>, number)

					; if(lfsr & 0x00000001){
					test lfsr, 00000001h
					jnz label_more

						; lfsr >>= 1;
						shr lfsr, 1
						jmp label_end

				label_more:

					; lfsr = ((lfsr ^ 0xea000001) >> 1) | 0x80000000;
					xor lfsr, 0ea000001h
					shr lfsr, 1
					or lfsr, 80000000h

				label_end:

			ENDM

			xor dword ptr [equivalent_xmm1], lfsr
			following_lfsr 0

			round  0,  3, 1, 2,  3
			round  2,  4, 2, 1,  4
			round  4,  5, 1, 2,  5
			round  6,  6, 2, 1,  6
			round  8,  7, 1, 2,  7
			round 10,  8, 2, 1,  8
			round 12,  9, 1, 2,  9
			round 14, 10, 2, 1, 10
			round 16, 11, 1, 2, 11
			round 18, 12, 2, 1, 12

			xor dword ptr [equivalent_xmm1], lfsr
			following_lfsr 1

			round 20,  3, 1, 2,  3
			round 22,  4, 2, 1,  4
			round 24,  5, 1, 2,  5
			round 26,  6, 2, 1,  6
			round 28,  7, 1, 2,  7
			round 30,  8, 2, 1,  8
			round 32,  9, 1, 2,  9
			round 34, 10, 2, 1, 10
			round 36, 11, 1, 2, 11
			round 38, 12, 2, 1, 12

			xor dword ptr [equivalent_xmm1], lfsr
			following_lfsr 2

			round 40,  3, 1, 2,  3
			round 42,  4, 2, 1,  4
			round 44,  5, 1, 2,  5
			round 46,  6, 2, 1,  6
			round 48,  7, 1, 2,  7
			round 50,  8, 2, 1,  8
			round 52,  9, 1, 2,  9
			round 54, 10, 2, 1, 10
			round 56, 11, 1, 2, 11
			round 58, 12, 2, 1, 12

			xor dword ptr [equivalent_xmm1], lfsr
			following_lfsr 3

			round 60,  3, 1, 2,  3
			round 62,  4, 2, 1,  4

		;******************************* rounds - end ****************************************

			; chunk_index++
			inc chunk_index
			; if(chunk_index < chunk_count) goto chunk_cycle
			cmp chunk_index, chunk_count
			jb chunk_cycle

	;************************* chunk cycle - end **************************************

	compress:

		; xmm_zero = 0;
		mov qword ptr [stack_variables + xmm_zero_offset + 0], 0
		mov qword ptr [stack_variables + xmm_zero_offset + 8], 0

		compress_round MACRO destination_xmm:REQ, source_xmm:REQ

			; first_argument = pointer to equivalent of xmm
			mov rcx, state
			add rcx, (destination_xmm - 1) * 16

			; second_argument = pointer to equivalent of xmm
			mov rdx, state
			add rdx, (source_xmm - 1) * 16

			; third_argument = xmm_zero
			mov r8, stack_variables
			add r8, xmm_zero_offset

			; sha256rnds2_common(byte * destination_xmm, const byte * source_xmm, const byte * xmm_zero)
			call sha256rnds2_common

		ENDM

		compress_round 3,  5
		compress_round 4,  6
		compress_round 3,  7
		compress_round 4,  8
		compress_round 3,  9
		compress_round 4, 10
		compress_round 3, 11
		compress_round 4, 12

		; rsi = state
		mov rsi, state
		; rdi = hash_argument
		mov rdi, qword ptr [r12 + hash_argument_offset]
		; #define sha2m_length (64)
		sha2m_length EQU 64
		; rcx = count of quadwords to copy
		mov rcx, sha2m_length / 8
		rep movsq

		; restore rbp and rsp
		mov rsp, rbp
		pop rbp

		; restore non-volatile registers
		pop rdi
		pop rsi
		pop rbx
		pop r15
		pop r14
		pop r13
		pop r12

		ret

	sha2m_hash_common ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END







