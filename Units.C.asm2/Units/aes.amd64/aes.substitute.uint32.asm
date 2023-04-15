INCLUDE aes.cpp.inc

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; uint32 aes_substitute_uint32(const uint32 value);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC aes_substitute_uint32
	aes_substitute_uint32 PROC

		; edx (value) = value
		mov edx, ecx
		; r9 = base address of array "const uint8 aes_substitute_box[256]"
		lea r9, aes_substitute_box
		; rcx (count register) = 4 (bytes of value)
		mov rcx, 4

		; cycle by bytes of value with index in rcx = 4...1

		;************************* value cycle *************************************

	value_cycle:

			; r10 = zero-extended dl
			movzx r10, dl
			; al = aes_substitute_box[r10];
			mov al, byte ptr [r9 + r10]
			; eax (result) rotate right for 1 byte - after 4 iteration "eax" contains result
			ror eax, 8
			; dl = next byte of value
			shr edx, 8

			; loop to begin of value cycle
			loop value_cycle

		;********************** value cycle - end **********************************

		ret

	aes_substitute_uint32 ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






