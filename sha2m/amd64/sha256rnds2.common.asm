_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; extern "C" proc sha256rnds2_common(byte * xmm1, const byte * xmm2, const byte * xmm0);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC sha256rnds2_common
	sha256rnds2_common PROC

				; rcx - assign for argument xmm1
				argument_xmm1 TEXTEQU <rcx>
				; rdx - assign for argument xmm2
				argument_xmm2 TEXTEQU <rdx>
				; r8 - assign for argument xmm0
				argument_xmm0 TEXTEQU <r8>

		; save non-volatile registers
		push r12
		push r14
		push r15

		; dword ptr [argument_xmm1 + offset_h]  - h
		offset_h EQU 0
		; dword ptr [argument_xmm1 + offset_g]  - g
		offset_g EQU 4
		; dword ptr [argument_xmm1 + offset_d]  - d
		offset_d EQU 8
		; dword ptr [argument_xmm1 + offset_c]  - c
		offset_c EQU 12

				; r12d - assign for f
				variable_f TEXTEQU <r12d>
				; edx  - assign for e
				variable_e TEXTEQU <edx>
				; r14d - assign for b
				variable_b TEXTEQU <r14d>
				; r15d - assign for a
				variable_a TEXTEQU <r15d>

		; variable_f = f from argument
		mov variable_f, dword ptr [argument_xmm2 +  0]
		; variable_e = e from argument
		; variable_b = b from argument
		mov variable_b, dword ptr [argument_xmm2 +  8]
		; variable_a = a from argument
		mov variable_a, dword ptr [argument_xmm2 + 12]
		; variable_e = e from argument
		mov variable_e, dword ptr [argument_xmm2 +  4]

	;************************* two rounds *******************************

		; one round of SHA2-256 permutation, index = 0,1
		round MACRO index:REQ

					; r11d - assign for s1
					s1 TEXTEQU <r11d>

			; s1 = ror(e, 6)
			mov s1, variable_e
			ror s1, 6
			; s1 ^= ror(e, 11)
			mov eax, variable_e
			ror eax, 11
			xor s1, eax
			; s1 ^= ror(e, 25)
			mov eax, variable_e
			ror eax, 25
			xor s1, eax

					; r10d - assign for ch
					variable_ch TEXTEQU <r10d>

			; ch = (e & f)
			mov variable_ch, variable_e
			and variable_ch, variable_f
			; eax = ((~e) & g)
			mov eax, variable_e
			not eax
			and eax, dword ptr [argument_xmm1 + offset_g]
			; ch ^= eax
			xor variable_ch, eax

					; r11d - reassign for temp1
					s1 TEXTEQU <undef>
					temp1 TEXTEQU <r11d>

			; temp1 = h + s1 + ch + ((uint32 *)xmm0)[i]

			; temp1 = h + s1
			add temp1, dword ptr [argument_xmm1 + offset_h]
			; temp1 += ch
			add temp1, variable_ch
			; temp1 += xmm0[index]
			add temp1, dword ptr [argument_xmm0 + index * 4]

					; r10d - reassign for s0
					variable_ch TEXTEQU <undef>
					s0 TEXTEQU <r10d>

			; s0 = ror(a, 2)
			mov s0, variable_a
			ror s0, 2
			; s0 ^= ror(a, 13)
			mov eax, variable_a
			ror eax, 13
			xor s0, eax
			; s0 ^= ror(a, 22)
			mov eax, variable_a
			ror eax, 22
			xor s0, eax

					; r9d - assign for maj
					maj TEXTEQU <r9d>

			; maj = (a & b)
			mov maj, variable_a
			and maj, variable_b
			; eax = (a & c)
			mov eax, variable_a
			and eax, dword ptr [argument_xmm1 + offset_c]
			; maj ^= eax
			xor maj, eax
			; eax = (b & c)
			mov eax, variable_b
			and eax, dword ptr [argument_xmm1 + offset_c]
			; maj ^= eax
			xor maj, eax

					; r10d - reassign for temp2
					s0 TEXTEQU <undef>
					temp2 TEXTEQU <r10d>

			; temp2 = s0 + maj
			add temp2, maj

			; h = g
			mov eax, dword ptr [argument_xmm1 + offset_g]
			mov dword ptr [argument_xmm1 + offset_h], eax
			; g = f
			mov dword ptr [argument_xmm1 + offset_g], variable_f
			; f = e
			mov variable_f, variable_e
			; e = d + temp1
			mov variable_e, dword ptr [argument_xmm1 + offset_d]
			add variable_e, temp1
			; d = c
			mov eax, dword ptr [argument_xmm1 + offset_c]
			mov dword ptr [argument_xmm1 + offset_d], eax
			; c = b
			mov dword ptr [argument_xmm1 + offset_c], variable_b
			; b = a
			mov variable_b, variable_a
			; a = temp1 + temp2
			mov variable_a, temp1
			add variable_a, temp2
		ENDM

		; 2 rounds
		round 0
		round 1

	;********************** two rounds - end ****************************

		; hgdc = feba

		; h = f
		mov dword ptr [argument_xmm1 + offset_h], variable_f
		; g = e
		mov dword ptr [argument_xmm1 + offset_g], variable_e
		; d = b
		mov dword ptr [argument_xmm1 + offset_d], variable_b
		; c = a
		mov dword ptr [argument_xmm1 + offset_c], variable_a

		; restore non-volatile registers
		pop r15
		pop r14
		pop r12

		ret

	sha256rnds2_common ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






