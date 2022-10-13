_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; proc proc byte_lock(byte * byte);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC byte_lock
	byte_lock PROC

		; al = marker of locked semaphore
		mov al, 1

	exchange_cycle:

		; Atomic exchange : byte <=> al (signal LOCK# is generated automatically for this instruction)
		xchg byte ptr [rcx], al
		; If byte is still occupied by another thread - repeat
		test al, al
		jnz exchange_cycle

		; Ready - byte is locked by this thread

		ret

	byte_lock ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






