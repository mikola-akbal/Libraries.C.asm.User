INCLUDE aes.cpp.inc

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; proc aes_inverse_substitute_state(byte * state);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC aes_inverse_substitute_state
	aes_inverse_substitute_state PROC

		; r8 (state, base address) = state
		mov r8, rcx
		; r9 = base address of array "const uint8 aes_inverse_substitute_box[256]"
		lea r9, aes_inverse_substitute_box
		; rcx (count register) = 16 (bytes of state)
		mov rcx, 16

		; cycle by state with values of index in rcx = 16...1

		;************************* state cycle *************************************

	state_cycle:

			; rax = zero-extended byte state[rcx - 1]
			movzx rax, byte ptr [r8 + rcx - 1]
			; dl = aes_inverse_substitute_box[al];
			mov dl, byte ptr [r9 + rax]
			; state[rcx - 1] = dl
			mov byte ptr [r8 + rcx - 1], dl

			; loop to begin of cycle by state
			loop state_cycle

		;********************** state cycle - end **********************************

		ret

	aes_inverse_substitute_state ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






