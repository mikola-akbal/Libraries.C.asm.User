_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; extern "C" proc sha256schedule_common(const byte * xor_area, byte * schedule);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC sha256schedule_common
	sha256schedule_common PROC

				; rcx - assign for xor_area
				xor_area TEXTEQU <rcx>
				; rdx - assign for schedule
				schedule TEXTEQU <rdx>

		; save non-volatile registers
		push rsi
		push rdi

		; rsi = xor_area
		mov rsi, xor_area
		; rdi = schedule
		mov rdi, schedule

		; Copy xor_area to begin of schedule (64 bytes)
		mov rcx, 8
		rep movsq

	;******************* word_cycle ***************************

				; rcx - reassign for index
				xor_area TEXTEQU <undef>
				index TEXTEQU <rcx>

		; index = 16
		mov index, 16

	word_cycle:

					; r10d - assign for wi15
					wi15 TEXTEQU <r10d>

			; wi15 = word[index - 15]
			mov wi15, dword ptr [schedule + index * 4 - 15 * 4]

					; r8d - assign for s0
					s0 TEXTEQU <r8d>

			; s0 = ror(wi15, 7)
			mov s0, wi15
			ror s0, 7
			; s0 ^= ror(wi15, 18)
			mov eax, wi15
			ror eax, 18
			xor s0, eax
			; s0 ^= (wi15 >> 3)
			shr wi15, 3
			xor s0, wi15

					; r10d - reassign for wi2
					wi15 TEXTEQU <undef>
					wi2 TEXTEQU <r10d>

			; wi2 = word[index - 2]
			mov wi2, dword ptr [schedule + index * 4 - 2 * 4]

					; r9d - assign for s1
					s1 TEXTEQU <r9d>

			; s1 = ror(wi2, 17)
			mov s1, wi2
			ror s1, 17
			; s1 ^= ror(wi2, 19)
			mov eax, wi2
			ror eax, 19
			xor s1, eax
			; s1 ^= (wi2 >> 10)
			shr wi2, 10
			xor s1, wi2

					wi2 TEXTEQU <undef>

					; r8d - reassign for sum: word[index - 16] + s0 + word[index - 7] + s1
					s0 TEXTEQU <undef>
					sum TEXTEQU <r8d>

			; sum = s0 + s1
			add sum, s1
			; sum += word[index - 16]
			add sum, dword ptr [schedule + index * 4 - 16 * 4]
			; sum += word[index - 7]
			add sum, dword ptr [schedule + index * 4 - 7 * 4]

			; word[index] = sum
			mov dword ptr [schedule + index * 4], sum

					sum TEXTEQU <undef>

			; index++
			inc index
			; if(index < 64) goto word_cycle
			cmp index, 64
			jb word_cycle

	;**************** word_cycle - end ***************************

		; restore non-volatile registers
		pop rdi
		pop rsi

		ret

	sha256schedule_common ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






