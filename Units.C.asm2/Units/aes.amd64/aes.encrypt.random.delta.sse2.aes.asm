INCLUDE aes.cpp.inc
INCLUDE units\random.amd64\random.inc

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; extern "C" proc aes_encrypt_random_delta_sse2_aes(byte * initial, byte * message, const uint count, const byte * expansion);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC aes_encrypt_random_delta_sse2_aes
	aes_encrypt_random_delta_sse2_aes PROC

		; save non-volatile registers
		push r12
		push r13
		push r14
		push r15
		push rbx

		; save rbp and rsp
		push rbp
		mov rbp, rsp

		; allocate space on the stack for variables

		saved_xmms_offset = 0
		saved_xmms_length = 10 * 16

		veil_offset = saved_xmms_offset + saved_xmms_length
		veil_length = 16

		total_length = veil_offset + veil_length

		; allocate space on the stack for storing non-volatile xmm's
		sub rsp, total_length
		; align rsp to 16 bytes boundary
		and rsp, not 15

		; save non-volatile xmm's
		movdqa xmmword ptr [rsp + saved_xmms_offset + 0 * 16], xmm6
		movdqa xmmword ptr [rsp + saved_xmms_offset + 1 * 16], xmm7
		movdqa xmmword ptr [rsp + saved_xmms_offset + 2 * 16], xmm8
		movdqa xmmword ptr [rsp + saved_xmms_offset + 3 * 16], xmm9
		movdqa xmmword ptr [rsp + saved_xmms_offset + 4 * 16], xmm10
		movdqa xmmword ptr [rsp + saved_xmms_offset + 5 * 16], xmm11
		movdqa xmmword ptr [rsp + saved_xmms_offset + 6 * 16], xmm12
		movdqa xmmword ptr [rsp + saved_xmms_offset + 7 * 16], xmm13
		movdqa xmmword ptr [rsp + saved_xmms_offset + 8 * 16], xmm14
		movdqa xmmword ptr [rsp + saved_xmms_offset + 9 * 16], xmm15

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

		; veil = initial
		movdqa xmm0, xmmword ptr [initial]
		movdqa xmmword ptr [rsp + veil_offset], xmm0

		; place round keys to xmm's
		movdqa xmm0,  xmmword ptr [expansion +  0 * 16]
		movdqa xmm1,  xmmword ptr [expansion +  1 * 16]
		movdqa xmm2,  xmmword ptr [expansion +  2 * 16]
		movdqa xmm3,  xmmword ptr [expansion +  3 * 16]
		movdqa xmm4,  xmmword ptr [expansion +  4 * 16]
		movdqa xmm5,  xmmword ptr [expansion +  5 * 16]
		movdqa xmm6,  xmmword ptr [expansion +  6 * 16]
		movdqa xmm7,  xmmword ptr [expansion +  7 * 16]
		movdqa xmm8,  xmmword ptr [expansion +  8 * 16]
		movdqa xmm9,  xmmword ptr [expansion +  9 * 16]
		movdqa xmm10, xmmword ptr [expansion + 10 * 16]
		movdqa xmm11, xmmword ptr [expansion + 11 * 16]
		movdqa xmm12, xmmword ptr [expansion + 12 * 16]
		movdqa xmm13, xmmword ptr [expansion + 13 * 16]
		movdqa xmm14, xmmword ptr [expansion + 14 * 16]

	;***************************** AES - encrypt initial *********************************

			; xmm15 - assign for state
			state TEXTEQU <xmm15>

			; state = initial
			movdqa state, xmmword ptr [initial]

			; add round_key_0
			pxor state, xmm0

			; rounds
			aesenc state, xmm1
			aesenc state, xmm2
			aesenc state, xmm3
			aesenc state, xmm4
			aesenc state, xmm5
			aesenc state, xmm6
			aesenc state, xmm7
			aesenc state, xmm8
			aesenc state, xmm9
			aesenc state, xmm10
			aesenc state, xmm11
			aesenc state, xmm12
			aesenc state, xmm13
			aesenclast state, xmm14

			; initial = state
			movdqa xmmword ptr [initial], state

	;************************** AES - encrypt initial - end ******************************

				; r13 - reassign for random_delta
				initial TEXTEQU <undef>
				random_delta TEXTEQU <r13>

		; random_delta = veil[0]
		mov random_delta, qword ptr [rsp + veil_offset]

		; if(count == 0) goto exit
		test count, count
		jz exit

	;***************************** AES - encrypt blocks *********************************

				; rbx - assign for index
				index TEXTEQU <rbx>

		; index = 0
		xor index, index

				; r12 - reassign for "block", actually contains right pointer to begin of message
				message TEXTEQU <undef>
				block TEXTEQU <r12>

	block_cycle:

			; state = current block in message
			movdqa state, xmmword ptr [block]

			; XOR veil
			pxor state, xmmword ptr [rsp + veil_offset]

			; add round_key_0
			pxor state, xmm0

			; rounds
			aesenc state, xmm1
			aesenc state, xmm2
			aesenc state, xmm3
			aesenc state, xmm4
			aesenc state, xmm5
			aesenc state, xmm6
			aesenc state, xmm7
			aesenc state, xmm8
			aesenc state, xmm9
			aesenc state, xmm10
			aesenc state, xmm11
			aesenc state, xmm12
			aesenc state, xmm13
			aesenclast state, xmm14

			; current block in message = state
			movdqa xmmword ptr [block], state

			; add random_delta to veil
			add qword ptr [rsp + veil_offset], random_delta
			adc qword ptr [rsp + veil_offset + 8], 0

			; block += 16 bytes (move pointer to next block in message)
			add block, 16
			; index++
			inc index
			; if(index < count) goto block_cycle
			cmp index, count
			jb block_cycle

					expansion TEXTEQU <undef>
					index TEXTEQU <undef>
					count TEXTEQU <undef>

	;************************** AES - encrypt blocks - end ******************************

	exit:

		; restore non-volatile xmm's
		movdqa xmm6,  xmmword ptr [rsp + saved_xmms_offset + 0 * 16]
		movdqa xmm7,  xmmword ptr [rsp + saved_xmms_offset + 1 * 16]
		movdqa xmm8,  xmmword ptr [rsp + saved_xmms_offset + 2 * 16]
		movdqa xmm9,  xmmword ptr [rsp + saved_xmms_offset + 3 * 16]
		movdqa xmm10, xmmword ptr [rsp + saved_xmms_offset + 4 * 16]
		movdqa xmm11, xmmword ptr [rsp + saved_xmms_offset + 5 * 16]
		movdqa xmm12, xmmword ptr [rsp + saved_xmms_offset + 6 * 16]
		movdqa xmm13, xmmword ptr [rsp + saved_xmms_offset + 7 * 16]
		movdqa xmm14, xmmword ptr [rsp + saved_xmms_offset + 8 * 16]
		movdqa xmm15, xmmword ptr [rsp + saved_xmms_offset + 9 * 16]

		; restore rbp and rsp
		mov rsp, rbp
		pop rbp

		; restore non-volatile registers
		pop rbx
		pop r15
		pop r14
		pop r13
		pop r12

		ret

	aes_encrypt_random_delta_sse2_aes ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






