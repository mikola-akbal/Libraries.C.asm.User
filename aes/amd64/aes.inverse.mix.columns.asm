INCLUDE aes.cpp.inc

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; proc aes_inverse_mix_columns(byte * state);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC aes_inverse_mix_columns
	aes_inverse_mix_columns PROC

		; save non-volatile registers
		push r12
		push r13
		push r14
		push r15

		; r8 (base address of state) = state
		mov r8, rcx

		; r9 = base address of array "const uint8 aes_multiply_by_9[256]"
		lea r9, aes_multiply_by_9
		; r11 = base address of array "const uint8 aes_multiply_by_11[256]"
		lea r11, aes_multiply_by_11
		; rdx = base address of array "const uint8 aes_multiply_by_13[256]"
		lea rdx, aes_multiply_by_13
		; r10 = base address of array "const uint8 aes_multiply_by_14[256]"
		lea r10, aes_multiply_by_14

		; rcx (count register) = 4 (columns)
		mov rcx, 4

		; cycle by columns with index of column in rcx = 4...1

		;************************* column cycle *************************************

	column_cycle:

			; uint8 value0 = state[column * 4 + 0];
			movzx r12, byte ptr [r8 + rcx * 4 - 4]
			; uint8 value1 = state[column * 4 + 1];
			movzx r13, byte ptr [r8 + rcx * 4 - 3]
			; uint8 value2 = state[column * 4 + 2];
			movzx r14, byte ptr [r8 + rcx * 4 - 2]
			; uint8 value3 = state[column * 4 + 3];
			movzx r15, byte ptr [r8 + rcx * 4 - 1]

			; state[column * 4 + 0] = aes_multiply_by_14[value0] ^ aes_multiply_by_11[value1] ^ aes_multiply_by_13[value2] ^ aes_multiply_by_9[value3];
			mov al, byte ptr [r10 + r12]
			xor al, byte ptr [r11 + r13]
			xor al, byte ptr [rdx + r14]
			xor al, byte ptr [r9 + r15]
			mov byte ptr [r8 + rcx * 4 - 4], al

			; state[column * 4 + 1] = aes_multiply_by_9[value0] ^ aes_multiply_by_14[value1] ^ aes_multiply_by_11[value2] ^ aes_multiply_by_13[value3];
			mov al, byte ptr [r9 + r12]
			xor al, byte ptr [r10 + r13]
			xor al, byte ptr [r11 + r14]
			xor al, byte ptr [rdx + r15]
			mov byte ptr [r8 + rcx * 4 - 3], al

			; state[column * 4 + 2] = aes_multiply_by_13[value0] ^ aes_multiply_by_9[value1] ^ aes_multiply_by_14[value2] ^ aes_multiply_by_11[value3];
			mov al, byte ptr [rdx + r12]
			xor al, byte ptr [r9 + r13]
			xor al, byte ptr [r10 + r14]
			xor al, byte ptr [r11 + r15]
			mov byte ptr [r8 + rcx * 4 - 2], al

			; state[column * 4 + 3] = aes_multiply_by_11[value0] ^ aes_multiply_by_13[value1] ^ aes_multiply_by_9[value2] ^ aes_multiply_by_14[value3];
			mov al, byte ptr [r11 + r12]
			xor al, byte ptr [rdx + r13]
			xor al, byte ptr [r9 + r14]
			xor al, byte ptr [r10 + r15]
			mov byte ptr [r8 + rcx * 4 - 1], al

			; loop to begin of cycle by columns
			loop column_cycle

		;********************** column cycle - end **********************************

		; restore non-volatile registers
		pop r15
		pop r14
		pop r13
		pop r12

		ret

	aes_inverse_mix_columns ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






