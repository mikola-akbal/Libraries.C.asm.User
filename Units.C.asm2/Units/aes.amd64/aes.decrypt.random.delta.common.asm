INCLUDE aes.inverse.shift.rows.inc
INCLUDE aes.inverse.substitute.state.inc
INCLUDE aes.inverse.mix.columns.inc

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; extern "C" proc aes_decrypt_random_delta_common(const byte * initial, byte * message, const uint count, const byte * inverse_expansion);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC aes_decrypt_random_delta_common
	aes_decrypt_random_delta_common PROC

		; save non-volatile registers
		push r12
		push r13
		push r14
		push r15
		push rbx
		push rdi
		push rsi

		; save rbp and rsp
		push rbp
		mov rbp, rsp

		; allocate variables on the stack:

		; [rbp - veil_offset] - "uint64 veil[2]"
		veil_offset = 16

		; allocate space
		sub rsp, veil_offset

				; r12 - assign for message
				message TEXTEQU <r12>

		; r12 = message
		mov message, rdx

				; r14 - assign for count
				count TEXTEQU <r14>

		; r14 = count
		mov count, r8

				; r15 - assign for inverse_expansion
				inverse_expansion TEXTEQU <r15>

		; r15 = inverse_expansion
		mov inverse_expansion, r9

				; rcx - assign for initial
				initial TEXTEQU <rcx>

		; copy initial to veil
		mov rax, qword ptr [initial]
		mov qword ptr [rbp - veil_offset], rax
		mov rax, qword ptr [initial + 8]
		mov qword ptr [rbp - veil_offset + 8], rax

	;***************************** AES - decrypt initial **************************************

				; r13 - assign for veil
				veil TEXTEQU <r13>

		; r13 = pointer to veil
		mov veil, rbp
		sub veil, veil_offset

		; aes_add_round_key(veil, inverse_expansion); (round_key_0)
		mov rax, qword ptr [inverse_expansion]
		xor qword ptr [veil], rax
		mov rax, qword ptr [inverse_expansion + 8]
		xor qword ptr [veil + 8], rax

		; cycle by rounds

				; rdi - assign for round
				round TEXTEQU <rdi>

		; round = 1
		mov round, 1

				; rsi - assign for inverse_expansion_offset
				inverse_expansion_offset TEXTEQU <rsi>

		; inverse_expansion_offset = 16 (bytes of offset to round key 1)
		mov inverse_expansion_offset, 16

		;************************* rounds cycle *************************************

	rounds_cycle_veil:

			; aes_inverse_shift_rows(veil);
			mov rcx, veil
			call aes_inverse_shift_rows
			; aes_inverse_substitute_state(veil);
			mov rcx, veil
			call aes_inverse_substitute_state
			; aes_inverse_mix_columns(veil);
			mov rcx, veil
			call aes_inverse_mix_columns

			; aes_add_round_key(veil, inverse_expansion + 16 * round);
			mov rax, qword ptr [inverse_expansion + inverse_expansion_offset]
			xor qword ptr [veil], rax
			mov rax, qword ptr [inverse_expansion + inverse_expansion_offset + 8]
			xor qword ptr [veil + 8], rax

			; inverse_expansion_offset += 16 bytes (move to next round key)
			add inverse_expansion_offset, 16
			; round++
			inc round
			; if(round <= 13) goto rounds_cycle_veil
			cmp round, 13
			jbe rounds_cycle_veil

		;********************** rounds cycle - end **********************************

		; aes_inverse_shift_rows(veil);
		mov rcx, veil
		call aes_inverse_shift_rows
		; aes_inverse_substitute_state(veil);
		mov rcx, veil
		call aes_inverse_substitute_state

		; aes_add_round_key(veil, inverse_expansion + 16 * 14);
		mov rax, qword ptr [inverse_expansion + inverse_expansion_offset]
		xor qword ptr [veil], rax
		mov rax, qword ptr [inverse_expansion + inverse_expansion_offset + 8]
		xor qword ptr [veil + 8], rax

	;************************** AES - decrypt initial - end ***********************************

				; r13 - reassign for random_delta
				veil TEXTEQU <undef>
				random_delta TEXTEQU <r13>

		; random_delta = veil[0]
		mov random_delta, qword ptr [rbp - veil_offset]

		; if(count == 0) goto exit
		test count, count
		jz exit

	;***************************** AES - decrypt blocks **************************************

				; rbx - assign for index
				index TEXTEQU <rbx>

		; index = 0
		xor index, index

				; r12 - reassign for "block", actually contains right pointer to begin of message
				message TEXTEQU <undef>
				block TEXTEQU <r12>

	block_cycle:

			; aes_add_round_key(block, inverse_expansion); (round_key_0)
			mov rax, qword ptr [inverse_expansion]
			xor qword ptr [block], rax
			mov rax, qword ptr [inverse_expansion + 8]
			xor qword ptr [block + 8], rax

			; cycle by rounds

			; round = 1
			mov round, 1

			; inverse_expansion_offset = 16 (bytes of offset to round key 1)
			mov inverse_expansion_offset, 16

			;************************* rounds cycle *************************************

	rounds_cycle_blocks:

				; aes_inverse_shift_rows(block);
				mov rcx, block
				call aes_inverse_shift_rows
				; aes_inverse_substitute_state(block);
				mov rcx, block
				call aes_inverse_substitute_state
				; aes_inverse_mix_columns(block);
				mov rcx, block
				call aes_inverse_mix_columns

				; aes_add_round_key(block, inverse_expansion + 16 * round);
				mov rax, qword ptr [inverse_expansion + inverse_expansion_offset]
				xor qword ptr [block], rax
				mov rax, qword ptr [inverse_expansion + inverse_expansion_offset + 8]
				xor qword ptr [block + 8], rax

				; inverse_expansion_offset += 16 bytes (move to next round key)
				add inverse_expansion_offset, 16
				; round++
				inc round
				; if(round <= 13) goto rounds_cycle_blocks
				cmp round, 13
				jbe rounds_cycle_blocks

						round TEXTEQU <undef>

			;********************** rounds cycle - end **********************************

			; aes_inverse_shift_rows(block);
			mov rcx, block
			call aes_inverse_shift_rows
			; aes_inverse_substitute_state(block);
			mov rcx, block
			call aes_inverse_substitute_state

			; aes_add_round_key(block, inverse_expansion + 16 * 14);
			mov rax, qword ptr [inverse_expansion + inverse_expansion_offset]
			xor qword ptr [block], rax
			mov rax, qword ptr [inverse_expansion + inverse_expansion_offset + 8]
			xor qword ptr [block + 8], rax

					inverse_expansion_offset TEXTEQU <undef>
					inverse_expansion TEXTEQU <undef>

			; XOR veil
			mov rax, qword ptr [rbp - veil_offset]
			xor qword ptr [block], rax
			mov rax, qword ptr [rbp - veil_offset + 8]
			xor qword ptr [block + 8], rax

			; add random_delta to veil
			add qword ptr [rbp - veil_offset], random_delta
			adc qword ptr [rbp - veil_offset + 8], 0

			; block += 16 bytes (move pointer to next block in message)
			add block, 16
			; index++
			inc index
			; if(index < count) goto block_cycle
			cmp index, count
			jb block_cycle

					index TEXTEQU <undef>
					count TEXTEQU <undef>

	;************************** AES - decrypt blocks - end ***********************************

	exit:

		; restore rbp and rsp
		mov rsp, rbp
		pop rbp

		; restore non-volatile registers
		pop rsi
		pop rdi
		pop rbx
		pop r15
		pop r14
		pop r13
		pop r12

		ret

	aes_decrypt_random_delta_common ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






