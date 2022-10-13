.model flat

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; proc byte_lock(byte * byte);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC _byte_lock
	_byte_lock PROC

		; al = marker of locked byte
		mov al, 1
		; ecx = address of byte
		mov ecx, dword ptr [esp + 4]

	exchange_cycle:

		; Atomic exchange : byte <=> al (signal LOCK# is generated automatically for this instruction)
		xchg byte ptr [ecx], al
		; If byte is still occupied by another thread - repeat
		test al, al
		jnz exchange_cycle

		; Ready - byte is locked by this thread

		ret

	_byte_lock ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






