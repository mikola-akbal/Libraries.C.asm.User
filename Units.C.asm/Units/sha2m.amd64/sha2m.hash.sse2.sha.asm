_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; extern "C" proc sha2m_hash_sse2_sha(const byte * message, const uint Length, byte * hash);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC sha2m_hash_sse2_sha
	sha2m_hash_sse2_sha PROC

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

		; [r12 + schedule_offset] - "byte schedule[256]"
		schedule_offset             EQU 0
		schedule_length             EQU 256

		; [r12 + saved_xmms_offset] - area for saving (xmm6...xmm12, xmm15)
		saved_xmms_offset           EQU schedule_offset + schedule_length
		saved_xmms_length           EQU 8 * 16

		; [r12 + xmm_container] - xmm container
		xmm_container_offset        EQU saved_xmms_offset + saved_xmms_length
		xmm_container_length        EQU 16

		; [r12 + length_argument_offset] - "const uint Length"
		length_argument_offset      EQU xmm_container_offset + xmm_container_length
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
				; at the same time it is pointer to schedule
				schedule TEXTEQU <r12>

		; stack_variables = schedule = pointer to stack variables area
		mov stack_variables, rsp

				; r13 - assign for message
				message TEXTEQU <r13>

		; r13 = message
		mov message, rcx

		; length_argument = Length
		mov qword ptr [stack_variables + length_argument_offset], rdx
		; hash_argument = hash
		mov qword ptr [stack_variables + hash_argument_offset], r8

		; save non-volatile xmms
		movdqa xmmword ptr [stack_variables + saved_xmms_offset + 0 * 16], xmm6
		movdqa xmmword ptr [stack_variables + saved_xmms_offset + 1 * 16], xmm7
		movdqa xmmword ptr [stack_variables + saved_xmms_offset + 2 * 16], xmm8
		movdqa xmmword ptr [stack_variables + saved_xmms_offset + 3 * 16], xmm9
		movdqa xmmword ptr [stack_variables + saved_xmms_offset + 4 * 16], xmm10
		movdqa xmmword ptr [stack_variables + saved_xmms_offset + 5 * 16], xmm11
		movdqa xmmword ptr [stack_variables + saved_xmms_offset + 6 * 16], xmm12
		movdqa xmmword ptr [stack_variables + saved_xmms_offset + 7 * 16], xmm15

		; registers (xmm1...xmm12) are state

		; memset(state, 0, sizeof(state));
		pxor xmm1,  xmm1
		pxor xmm2,  xmm2
		pxor xmm3,  xmm3
		pxor xmm4,  xmm4
		pxor xmm5,  xmm5
		pxor xmm6,  xmm6
		pxor xmm7,  xmm7
		pxor xmm8,  xmm8
		pxor xmm9,  xmm9
		pxor xmm10, xmm10
		pxor xmm11, xmm11
		; xmm12 is initialized lower by "movq", high 64 bits are set to zero
		;pxor xmm12, xmm12

		; *(uint64 *)xmm12 = (uint64)(Length * 8);
		mov rax, qword ptr [stack_variables + length_argument_offset]
		mov rcx, rax
		shl rcx, 3
		movq xmm12, rcx

				; r14d - assign for lfsr
				lfsr TEXTEQU <r14d>

		; uint32 lfsr = 0x00000001;
		mov lfsr, 00000001h

				; r15 - assign for chunk_count
				chunk_count TEXTEQU <r15>

		; chunk_count = Length / 64
		mov chunk_count, rax
		shr chunk_count, 6
		; if(Length % 64) chunk_count++
		test rax, 000000000000003Fh
		jz continue0

			; chunk_count++
			inc chunk_count

	continue0:

	;**************************** chunk cycle *****************************************

		; if(chunk_count == 0) goto compress - no chunks, no processing
		test chunk_count, chunk_count
		jz compress

				; rbx - assign for chunk_index
				chunk_index TEXTEQU <rbx>

		; chunk_index = 0
		xor chunk_index, chunk_index

	chunk_cycle:

					; rsi - assign for "byte * chunk"
					chunk TEXTEQU <rsi>

					; rdx - assign for "chunk_index * 64"
					chunk_index_mul_64 TEXTEQU <rdx>

			; chunk_index_mul_64 = chunk_index * 64
			mov chunk_index_mul_64, chunk_index
			shl chunk_index_mul_64, 6

			; chunk = message + chunk_index * 64
			mov chunk, message
			add chunk, chunk_index_mul_64

					message TEXTEQU <undef>

					; r9 - assign for chunk_length
					chunk_length TEXTEQU <r9>

			; if(chunk_index == chunk_count - 1) chunk_length = Length - chunk_index * 64
			; else chunk_length = 64

			; chunk_length can be: 1...64 bytes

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

				; chunk_length = Length - chunk_index * 64
				mov chunk_length, qword ptr [stack_variables + length_argument_offset]
				sub chunk_length, chunk_index_mul_64

						chunk_index_mul_64 TEXTEQU <undef>

	continue2:

			; XOR chunk to state

					; r10 - assign for sixteens - count of whole 16-byte segments
					sixteens TEXTEQU <r10>

			; sixteens = chunk_length / 16
			mov sixteens, chunk_length
			shr sixteens, 4

			; sixteens can be: 0...4

			; if(sixteens == 4) goto four
			cmp sixteens, 4
			je xor_four

			; if(sixteens == 0) goto xor_residue
			test sixteens, sixteens
			jz xor_residue

			; XOR whole xmm
			pxor xmm1, xmmword ptr [chunk + 0 * 16]

			; if(sixteens == 1) goto xor_residue
			cmp sixteens, 1
			je xor_residue

			; XOR whole xmm
			pxor xmm2, xmmword ptr [chunk + 1 * 16]

			; if(sixteens == 2) goto xor_residue
			cmp sixteens, 2
			je xor_residue

			; XOR whole xmm
			pxor xmm3, xmmword ptr [chunk + 2 * 16]

	xor_residue:

			; if((chunk_length % 16) == 0) goto xor_ready
			test chunk_length, 000000000000000Fh
			jz xor_ready

			; xmm0 = 0
			pxor xmm0, xmm0
			; xmm_container = 0
			movdqa xmmword ptr [stack_variables + xmm_container_offset], xmm0

			; rax = sixteens * 16
			mov rax, sixteens
			shl rax, 4

					; rsi - reassign for pointer to residue
					chunk TEXTEQU <undef>
					residue TEXTEQU <rsi>

			; move pointer to residue
			add residue, rax

			; rdi = xmm_container
			mov rdi, stack_variables
			add rdi, xmm_container_offset

			; rcx (count of bytes to copy) = chunk_length - sixteens * 16
			mov rcx, chunk_length
			sub rcx, rax

					chunk_length TEXTEQU <undef>
					residue TEXTEQU <undef>

			; copy residue of bytes
			rep movsb

			; if(sixteens == 0) goto xor_to_xmm1
			test sixteens, sixteens
			jz xor_to_xmm1
			; if(sixteens == 1) goto xor_to_xmm2
			cmp sixteens, 1
			je xor_to_xmm2
			; if(sixteens == 2) goto xor_to_xmm3
			cmp sixteens, 2
			je xor_to_xmm3

					sixteens TEXTEQU <undef>

				; else - (sixteens == 3) - xor to xmm4
				pxor xmm4, xmmword ptr [stack_variables + xmm_container_offset]
				jmp xor_ready

	xor_to_xmm1:

				pxor xmm1, xmmword ptr [stack_variables + xmm_container_offset]
				jmp xor_ready

	xor_to_xmm2:

				pxor xmm2, xmmword ptr [stack_variables + xmm_container_offset]
				jmp xor_ready

	xor_to_xmm3:

				pxor xmm3, xmmword ptr [stack_variables + xmm_container_offset]
				jmp xor_ready

	xor_four:

					; chunk is rsi here - new define after jump
					chunk TEXTEQU <rsi>

			; XOR whole xmms
			pxor xmm1, xmmword ptr [chunk + 0 * 16]
			pxor xmm2, xmmword ptr [chunk + 1 * 16]
			pxor xmm3, xmmword ptr [chunk + 2 * 16]
			pxor xmm4, xmmword ptr [chunk + 3 * 16]

					chunk TEXTEQU <undef>

	xor_ready:

			; expand "xor_area" to schedule

			; Copy "xor_area" to begin of schedule (64 bytes)
			movdqa xmmword ptr [schedule + 0 * 16], xmm1
			movdqa xmmword ptr [schedule + 1 * 16], xmm2
			movdqa xmmword ptr [schedule + 2 * 16], xmm3
			movdqa xmmword ptr [schedule + 3 * 16], xmm4

			; index = 0...11
			schedule_round MACRO index:REQ
				; xmm0 = w0.w1.w2.w3
				movdqa xmm0, xmmword ptr [schedule + index * 16 + 0 * 16]
				; xmm0 = w[i-16] + s0
				sha256msg1 xmm0, xmmword ptr [schedule + index * 16 + 1 * 16]
				; xmm15 = w[i-7] - "movdqu" because offset 36 has NO 16-bytes levelling
				movdqu xmm15, xmmword ptr [schedule + index * 16 + 36]
				; xmm0 += w[i-7]
				paddd xmm0, xmm15
				; xmm0 += s1
				sha256msg2 xmm0, xmmword ptr [schedule + index * 16 + 3 * 16]
				; write to schedule
				movdqa xmmword ptr [schedule + index * 16 + 4 * 16], xmm0
			ENDM

			schedule_round  0
			schedule_round  1
			schedule_round  2
			schedule_round  3
			schedule_round  4
			schedule_round  5
			schedule_round  6
			schedule_round  7
			schedule_round  8
			schedule_round  9
			schedule_round 10
			schedule_round 11

		;********************************* rounds ********************************************

			; round_keys - index of first round key: 0,2,4...62
			; destination_1_xmm  }
			; source_1_xmm       }  xmm's of permutations
			; destination_2_xmm  }
			; source_2_xmm       }
			round MACRO round_keys:REQ, destination_1_xmm:REQ, source_1_xmm:REQ, destination_2_xmm:REQ, source_2_xmm:REQ

				IF round_keys mod 4
					; move high half of xmm0 with next 2 round keys to low half of xmm0
					psrldq xmm0, 8
				ELSE
					; load to xmm0 next 4 round keys
					movdqa xmm0, xmmword ptr [schedule + round_keys * 4]
				ENDIF

				sha256rnds2 @CatStr(<xmm>, destination_1_xmm), @CatStr(<xmm>, source_1_xmm), xmm0
				sha256rnds2 @CatStr(<xmm>, destination_2_xmm), @CatStr(<xmm>, source_2_xmm), xmm0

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

			movd xmm0, lfsr
			pxor xmm1, xmm0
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

			movd xmm0, lfsr
			pxor xmm1, xmm0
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

			movd xmm0, lfsr
			pxor xmm1, xmm0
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

			movd xmm0, lfsr
			pxor xmm1, xmm0
			following_lfsr 3

			round 60,  3, 1, 2,  3
			round 62,  4, 2, 1,  4

		;******************************* rounds - end ****************************************

			; chunk_index++
			inc chunk_index
			; if(chunk_index < chunk_count) goto chunk_cycle
			cmp chunk_index, chunk_count
			jb chunk_cycle

					chunk_index TEXTEQU <undef>
					chunk_count TEXTEQU <undef>

	;************************* chunk cycle - end **************************************

	compress:

		pxor xmm0, xmm0

		sha256rnds2 xmm3, xmm5,  xmm0
		sha256rnds2 xmm4, xmm6,  xmm0
		sha256rnds2 xmm3, xmm7,  xmm0
		sha256rnds2 xmm4, xmm8,  xmm0
		sha256rnds2 xmm3, xmm9,  xmm0
		sha256rnds2 xmm4, xmm10, xmm0
		sha256rnds2 xmm3, xmm11, xmm0
		sha256rnds2 xmm4, xmm12, xmm0

		; rax = hash_argument
		mov rax, qword ptr [stack_variables + hash_argument_offset]
		; save first 64 bytes of state to "hash"
		movdqa xmmword ptr [rax + 0 * 16], xmm1
		movdqa xmmword ptr [rax + 1 * 16], xmm2
		movdqa xmmword ptr [rax + 2 * 16], xmm3
		movdqa xmmword ptr [rax + 3 * 16], xmm4

		; restore non-volatile xmms
		movdqa xmm6,  xmmword ptr [stack_variables + saved_xmms_offset + 0 * 16]
		movdqa xmm7,  xmmword ptr [stack_variables + saved_xmms_offset + 1 * 16]
		movdqa xmm8,  xmmword ptr [stack_variables + saved_xmms_offset + 2 * 16]
		movdqa xmm9,  xmmword ptr [stack_variables + saved_xmms_offset + 3 * 16]
		movdqa xmm10, xmmword ptr [stack_variables + saved_xmms_offset + 4 * 16]
		movdqa xmm11, xmmword ptr [stack_variables + saved_xmms_offset + 5 * 16]
		movdqa xmm12, xmmword ptr [stack_variables + saved_xmms_offset + 6 * 16]
		movdqa xmm15, xmmword ptr [stack_variables + saved_xmms_offset + 7 * 16]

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

	sha2m_hash_sse2_sha ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END







