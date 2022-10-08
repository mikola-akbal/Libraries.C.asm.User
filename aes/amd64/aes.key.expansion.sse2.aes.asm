_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; proc aes_key_expansion_sse2_aes(const byte * key, byte * expansion, byte * inverse_expansion);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC aes_key_expansion_sse2_aes
	aes_key_expansion_sse2_aes PROC

		; xmm1 = low 16 bytes of key
		movdqa xmm1,  xmmword ptr [rcx]
		; xmm3 = high 16 bytes of key
		movdqa xmm3,  xmmword ptr [rcx + 16]

		; copy first 32 bytes of key to expansion
		movdqa xmmword ptr [rdx], xmm1
		movdqa xmmword ptr [rdx + 16], xmm3

		aeskeygenassist xmm2, xmm3, 01h
		call subroutine_0
		movdqa xmmword ptr [rdx + 32], xmm1

		aeskeygenassist xmm2, xmm1, 00h
		call subroutine_1
		movdqa xmmword ptr [rdx + 48], xmm3

		aeskeygenassist xmm2, xmm3, 02h
		call subroutine_0
		movdqa xmmword ptr [rdx + 64], xmm1

		aeskeygenassist xmm2, xmm1, 00h
		call subroutine_1
		movdqa xmmword ptr [rdx + 80], xmm3

		aeskeygenassist xmm2, xmm3, 04h
		call subroutine_0
		movdqa xmmword ptr [rdx + 96], xmm1

		aeskeygenassist xmm2, xmm1, 00h
		call subroutine_1
		movdqa xmmword ptr [rdx + 112], xmm3

		aeskeygenassist xmm2, xmm3, 08h
		call subroutine_0
		movdqa xmmword ptr [rdx + 128], xmm1

		aeskeygenassist xmm2, xmm1, 00h
		call subroutine_1
		movdqa xmmword ptr [rdx + 144], xmm3

		aeskeygenassist xmm2, xmm3, 10h
		call subroutine_0
		movdqa xmmword ptr [rdx + 160], xmm1

		aeskeygenassist xmm2, xmm1, 00h
		call subroutine_1
		movdqa xmmword ptr [rdx + 176], xmm3

		aeskeygenassist xmm2, xmm3, 20h
		call subroutine_0
		movdqa xmmword ptr [rdx + 192], xmm1

		aeskeygenassist xmm2, xmm1, 00h
		call subroutine_1
		movdqa xmmword ptr [rdx + 208], xmm3

		aeskeygenassist xmm2, xmm3, 40h
		call subroutine_0
		movdqa xmmword ptr [rdx + 224], xmm1

		; inverse

		; inverse_round_key[0] = round_key[14]
		movdqa xmm0, xmmword ptr [rdx + 14 * 16]
		movdqa xmmword ptr [r8], xmm0

		; inverse_round_key[i (1...13)] = inverse_mix_columns(round_key[14 - i])

		movdqa xmm0, xmmword ptr [rdx + 13 * 16]
		aesimc xmm2, xmm0
		movdqa xmmword ptr [r8 + 1 * 16], xmm2

		movdqa xmm0, xmmword ptr [rdx + 12 * 16]
		aesimc xmm2, xmm0
		movdqa xmmword ptr [r8 + 2 * 16], xmm2

		movdqa xmm0, xmmword ptr [rdx + 11 * 16]
		aesimc xmm2, xmm0
		movdqa xmmword ptr [r8 + 3 * 16], xmm2

		movdqa xmm0, xmmword ptr [rdx + 10 * 16]
		aesimc xmm2, xmm0
		movdqa xmmword ptr [r8 + 4 * 16], xmm2

		movdqa xmm0, xmmword ptr [rdx + 9 * 16]
		aesimc xmm2, xmm0
		movdqa xmmword ptr [r8 + 5 * 16], xmm2

		movdqa xmm0, xmmword ptr [rdx + 8 * 16]
		aesimc xmm2, xmm0
		movdqa xmmword ptr [r8 + 6 * 16], xmm2

		movdqa xmm0, xmmword ptr [rdx + 7 * 16]
		aesimc xmm2, xmm0
		movdqa xmmword ptr [r8 + 7 * 16], xmm2

		movdqa xmm0, xmmword ptr [rdx + 6 * 16]
		aesimc xmm2, xmm0
		movdqa xmmword ptr [r8 + 8 * 16], xmm2

		movdqa xmm0, xmmword ptr [rdx + 5 * 16]
		aesimc xmm2, xmm0
		movdqa xmmword ptr [r8 + 9 * 16], xmm2

		movdqa xmm0, xmmword ptr [rdx + 4 * 16]
		aesimc xmm2, xmm0
		movdqa xmmword ptr [r8 + 10 * 16], xmm2

		movdqa xmm0, xmmword ptr [rdx + 3 * 16]
		aesimc xmm2, xmm0
		movdqa xmmword ptr [r8 + 11 * 16], xmm2

		movdqa xmm0, xmmword ptr [rdx + 2 * 16]
		aesimc xmm2, xmm0
		movdqa xmmword ptr [r8 + 12 * 16], xmm2

		movdqa xmm0, xmmword ptr [rdx + 1 * 16]
		aesimc xmm2, xmm0
		movdqa xmmword ptr [r8 + 13 * 16], xmm2

		; inverse_round_key[14] = round_key[0]
		movdqa xmm0, xmmword ptr [rdx]
		movdqa xmmword ptr [r8 + 14 * 16], xmm0

		ret

		subroutine_0:

		pshufd xmm2, xmm2, 0FFh
		movdqa xmm4, xmm1
		pslldq xmm4, 4
		pxor xmm1, xmm4
		pslldq xmm4, 4
		pxor xmm1, xmm4
		pslldq xmm4, 4
		pxor xmm1, xmm4
		pxor xmm1, xmm2
		ret

		subroutine_1:

		pshufd xmm2, xmm2, 0AAh
		movdqa xmm4, xmm3
		pslldq xmm4, 4
		pxor xmm3, xmm4
		pslldq xmm4, 4
		pxor xmm3, xmm4
		pslldq xmm4, 4
		pxor xmm3, xmm4
		pxor xmm3, xmm2
		ret

	aes_key_expansion_sse2_aes ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






