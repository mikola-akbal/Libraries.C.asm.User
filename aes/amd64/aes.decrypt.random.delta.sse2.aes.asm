_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; extern "C" proc aes_decrypt_random_delta_sse2_aes(const byte * initial, byte * message, const uint count, const byte * inverse_expansion);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC aes_decrypt_random_delta_sse2_aes
	aes_decrypt_random_delta_sse2_aes PROC

		; save rbp and rsp
		push rbp
		mov rbp, rsp

		; allocate space on the stack for variables

		saved_xmms_offset = 0
		saved_xmms_length = 10 * 16

		veil_offset = saved_xmms_offset + saved_xmms_length
		veil_length = 16

		total_length = veil_offset + veil_length

		; allocate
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

				; rdx - assign for message
				message TEXTEQU <rdx>

				; rcx - assign for initial
				initial TEXTEQU <rcx>

				; r8 - assign for count
				count TEXTEQU <r8>

				; r9 - assign for inverse_expansion
				inverse_expansion TEXTEQU <r9>

		; place round keys to xmm's
		movdqa xmm0,  xmmword ptr [inverse_expansion +  0 * 16]
		movdqa xmm1,  xmmword ptr [inverse_expansion +  1 * 16]
		movdqa xmm2,  xmmword ptr [inverse_expansion +  2 * 16]
		movdqa xmm3,  xmmword ptr [inverse_expansion +  3 * 16]
		movdqa xmm4,  xmmword ptr [inverse_expansion +  4 * 16]
		movdqa xmm5,  xmmword ptr [inverse_expansion +  5 * 16]
		movdqa xmm6,  xmmword ptr [inverse_expansion +  6 * 16]
		movdqa xmm7,  xmmword ptr [inverse_expansion +  7 * 16]
		movdqa xmm8,  xmmword ptr [inverse_expansion +  8 * 16]
		movdqa xmm9,  xmmword ptr [inverse_expansion +  9 * 16]
		movdqa xmm10, xmmword ptr [inverse_expansion + 10 * 16]
		movdqa xmm11, xmmword ptr [inverse_expansion + 11 * 16]
		movdqa xmm12, xmmword ptr [inverse_expansion + 12 * 16]
		movdqa xmm13, xmmword ptr [inverse_expansion + 13 * 16]
		movdqa xmm14, xmmword ptr [inverse_expansion + 14 * 16]

	;***************************** AES - decrypt initial *********************************

			; xmm15 - assign for state
			state TEXTEQU <xmm15>

			; state = initial
			movdqa state, xmmword ptr [initial]

			; add round_key_0
			pxor state, xmm0

			; rounds
			aesdec state, xmm1
			aesdec state, xmm2
			aesdec state, xmm3
			aesdec state, xmm4
			aesdec state, xmm5
			aesdec state, xmm6
			aesdec state, xmm7
			aesdec state, xmm8
			aesdec state, xmm9
			aesdec state, xmm10
			aesdec state, xmm11
			aesdec state, xmm12
			aesdec state, xmm13
			aesdeclast state, xmm14

			; veil = state
			movdqa xmmword ptr [rsp + veil_offset], state

	;************************** AES - decrypt initial - end ******************************

				; rcx - reassign for random_delta
				initial TEXTEQU <undef>
				random_delta TEXTEQU <rcx>

		; random_delta = veil[0]
		mov random_delta, qword ptr [rsp + veil_offset]

		; if(count == 0) goto exit
		test count, count
		jz exit

	;***************************** AES - decrypt blocks *********************************

				; r10 - assign for index
				index TEXTEQU <r10>

		; index = 0
		xor index, index

				; rdx - reassign for "block", actually contains right pointer to begin of message
				message TEXTEQU <undef>
				block TEXTEQU <rdx>

	block_cycle:

			; state = current block in message
			movdqa state, xmmword ptr [block]

			; add round_key_0
			pxor state, xmm0

			; rounds
			aesdec state, xmm1
			aesdec state, xmm2
			aesdec state, xmm3
			aesdec state, xmm4
			aesdec state, xmm5
			aesdec state, xmm6
			aesdec state, xmm7
			aesdec state, xmm8
			aesdec state, xmm9
			aesdec state, xmm10
			aesdec state, xmm11
			aesdec state, xmm12
			aesdec state, xmm13
			aesdeclast state, xmm14

			; XOR veil
			pxor state, xmmword ptr [rsp + veil_offset]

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

					inverse_expansion TEXTEQU <undef>
					index TEXTEQU <undef>
					count TEXTEQU <undef>

	;************************** AES - decrypt blocks - end ******************************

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

		ret

	aes_decrypt_random_delta_sse2_aes ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






