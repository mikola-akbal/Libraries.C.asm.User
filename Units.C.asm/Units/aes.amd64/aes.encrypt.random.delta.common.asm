INCLUDE aes.cpp.inc
INCLUDE Units\random.amd64\random.inc

INCLUDE aes.shift.rows.inc
INCLUDE aes.substitute.state.inc
INCLUDE aes.mix.columns.inc

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; extern "C" proc aes_encrypt_random_delta_common(byte * initial, byte * message, const uint count, const byte * expansion);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC aes_encrypt_random_delta_common
	aes_encrypt_random_delta_common PROC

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

				; r13 - assign for initial
				initial TEXTEQU <r13>

		; r13 = initial
		mov initial, rcx

				; r14 - assign for count
				count TEXTEQU <r14>

		; r14 = count
		mov count, r8

				; r15 - assign for expansion
				expansion TEXTEQU <r15>

		; r15 = expansion
		mov expansion, r9

		; generate initial

	IFDEF AES_PERFORMANCE_PROFILING

		; rax (begin) = time_stamp_counter()
		call time_stamp_counter
		; save begin to the stack
		push rax

	ENDIF

		; rax = random()
		call random
		; low 8 bytes of initial = rax
		mov qword ptr [initial], rax
		; rax = random()
		call random
		; high 8 bytes of initial = rax
		mov qword ptr [initial + 8], rax

	IFDEF AES_PERFORMANCE_PROFILING

		; rax (current) = time_stamp_counter()
		call time_stamp_counter
		; restore begin from the stack
		pop rcx
		; rax = current - begin
		sub rax, rcx
		; add to performance counter
		add qword ptr aes_performance_random, rax

	ENDIF

		; copy initial to veil
		mov rax, qword ptr [initial]
		mov qword ptr [rbp - veil_offset], rax
		mov rax, qword ptr [initial + 8]
		mov qword ptr [rbp - veil_offset + 8], rax

	;***************************** AES - encrypt initial **************************************

		; aes_add_round_key(initial, expansion); (round_key_0)
		mov rax, qword ptr [expansion]
		xor qword ptr [initial], rax
		mov rax, qword ptr [expansion + 8]
		xor qword ptr [initial + 8], rax

		; cycle by rounds

				; rdi - assign for round
				round TEXTEQU <rdi>

		; round = 1
		mov round, 1

				; rsi - assign for expansion_offset
				expansion_offset TEXTEQU <rsi>

		; expansion_offset = 16 (bytes of offset to round key 1)
		mov expansion_offset, 16

		;************************* rounds cycle *************************************

	rounds_cycle_initial:

			; aes_shift_rows(initial);
			mov rcx, initial
			call aes_shift_rows
			; aes_substitute_state(initial);
			mov rcx, initial
			call aes_substitute_state
			; aes_mix_columns(initial);
			mov rcx, initial
			call aes_mix_columns

			; aes_add_round_key(initial, expansion + 16 * round);
			mov rax, qword ptr [expansion + expansion_offset]
			xor qword ptr [initial], rax
			mov rax, qword ptr [expansion + expansion_offset + 8]
			xor qword ptr [initial + 8], rax

			; expansion_offset += 16 bytes (move to next round key)
			add expansion_offset, 16
			; round++
			inc round
			; if(round <= 13) goto rounds_cycle_initial
			cmp round, 13
			jbe rounds_cycle_initial

		;********************** rounds cycle - end **********************************

		; aes_shift_rows(initial);
		mov rcx, initial
		call aes_shift_rows
		; aes_substitute_state(initial);
		mov rcx, initial
		call aes_substitute_state

		; aes_add_round_key(initial, expansion + 16 * 14);
		mov rax, qword ptr [expansion + expansion_offset]
		xor qword ptr [initial], rax
		mov rax, qword ptr [expansion + expansion_offset + 8]
		xor qword ptr [initial + 8], rax

	;************************** AES - encrypt initial - end ***********************************

				; r13 - reassign for random_delta
				initial TEXTEQU <undef>
				random_delta TEXTEQU <r13>

		; random_delta = veil[0]
		mov random_delta, qword ptr [rbp - veil_offset]

		; if(count == 0) goto exit
		test count, count
		jz exit

	;***************************** AES - encrypt blocks **************************************

				; rbx - assign for index
				index TEXTEQU <rbx>

		; index = 0
		xor index, index

				; r12 - reassign for "block", actually contains right pointer to begin of message
				message TEXTEQU <undef>
				block TEXTEQU <r12>

	block_cycle:

			; XOR veil
			mov rax, qword ptr [rbp - veil_offset]
			xor qword ptr [block], rax
			mov rax, qword ptr [rbp - veil_offset + 8]
			xor qword ptr [block + 8], rax

			; aes_add_round_key(block, expansion); (round_key_0)
			mov rax, qword ptr [expansion]
			xor qword ptr [block], rax
			mov rax, qword ptr [expansion + 8]
			xor qword ptr [block + 8], rax

			; cycle by rounds

			; round = 1
			mov round, 1

			; expansion_offset = 16 (bytes of offset to round key 1)
			mov expansion_offset, 16

			;************************* rounds cycle *************************************

	rounds_cycle_blocks:

				; aes_shift_rows(block);
				mov rcx, block
				call aes_shift_rows
				; aes_substitute_state(block);
				mov rcx, block
				call aes_substitute_state
				; aes_mix_columns(block);
				mov rcx, block
				call aes_mix_columns

				; aes_add_round_key(block, expansion + 16 * round);
				mov rax, qword ptr [expansion + expansion_offset]
				xor qword ptr [block], rax
				mov rax, qword ptr [expansion + expansion_offset + 8]
				xor qword ptr [block + 8], rax

				; expansion_offset += 16 bytes (move to next round key)
				add expansion_offset, 16
				; round++
				inc round
				; if(round <= 13) goto rounds_cycle_blocks
				cmp round, 13
				jbe rounds_cycle_blocks

						round TEXTEQU <undef>

			;********************** rounds cycle - end **********************************

			; aes_shift_rows(block);
			mov rcx, block
			call aes_shift_rows
			; aes_substitute_state(block);
			mov rcx, block
			call aes_substitute_state

			; aes_add_round_key(block, expansion + 16 * 14);
			mov rax, qword ptr [expansion + expansion_offset]
			xor qword ptr [block], rax
			mov rax, qword ptr [expansion + expansion_offset + 8]
			xor qword ptr [block + 8], rax

					expansion_offset TEXTEQU <undef>
					expansion TEXTEQU <undef>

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

	;************************** AES - encrypt blocks - end ***********************************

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

	aes_encrypt_random_delta_common ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






