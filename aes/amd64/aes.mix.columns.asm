INCLUDE aes.cpp.inc

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; proc aes_mix_columns(byte * state);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC aes_mix_columns
	aes_mix_columns PROC

		; save non-volatile registers
		push r14
		push r15

		; r8 (base address of state) = state
		mov r8, rcx
		; r10 = base address of array "const uint8 aes_multiply_by_2[256]"
		lea r10, aes_multiply_by_2
		; r11 = base address of array "const uint8 aes_multiply_by_3[256]"
		lea r11, aes_multiply_by_3

		; rcx (count register) = 4 (columns)
		mov rcx, 4

		; cycle by columns with index of column in rcx = 4...1

		;************************* column cycle *************************************

	column_cycle:

			; uint8 value0 = state[column * 4 + 0];
			movzx rdx, byte ptr [r8 + rcx * 4 - 4]
			; uint8 value1 = state[column * 4 + 1];
			movzx r9, byte ptr [r8 + rcx * 4 - 3]
			; uint8 value2 = state[column * 4 + 2];
			movzx r14, byte ptr [r8 + rcx * 4 - 2]
			; uint8 value3 = state[column * 4 + 3];
			movzx r15, byte ptr [r8 + rcx * 4 - 1]

			; state[column * 4 + 0] = aes_multiply_by_2[value0] ^ aes_multiply_by_3[value1] ^ value2 ^ value3;
			mov al, byte ptr [r10 + rdx]
			xor al, byte ptr [r11 + r9]
			xor rax, r14
			xor rax, r15
			mov byte ptr [r8 + rcx * 4 - 4], al

			; state[column * 4 + 1] = value0 ^ aes_multiply_by_2[value1] ^ aes_multiply_by_3[value2] ^ value3;
			mov rax, rdx
			xor al, byte ptr [r10 + r9]
			xor al, byte ptr [r11 + r14]
			xor rax, r15
			mov byte ptr [r8 + rcx * 4 - 3], al

			; state[column * 4 + 2] = value0 ^ value1 ^ aes_multiply_by_2[value2] ^ aes_multiply_by_3[value3];
			mov rax, rdx
			xor rax, r9
			xor al, byte ptr [r10 + r14]
			xor al, byte ptr [r11 + r15]
			mov byte ptr [r8 + rcx * 4 - 2], al

			; state[column * 4 + 3] = aes_multiply_by_3[value0] ^ value1 ^ value2 ^ aes_multiply_by_2[value3];
			mov al, byte ptr [r11 + rdx]
			xor rax, r9
			xor rax, r14
			xor al, byte ptr [r10 + r15]
			mov byte ptr [r8 + rcx * 4 - 1], al

			; loop to begin of cycle by columns
			loop column_cycle

		;********************** column cycle - end **********************************

		; restore non-volatile registers
		pop r15
		pop r14

		ret

	aes_mix_columns ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






