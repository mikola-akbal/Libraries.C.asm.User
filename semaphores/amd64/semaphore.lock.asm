_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; proc semaphore_lock(byte * semaphore);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC semaphore_lock
	semaphore_lock PROC

		; al = marker of locked semaphore
		mov al, 1

	exchange_cycle:

		; Atomic exchange : semaphore <=> al (signal LOCK# is generated automatically for this instruction)
		xchg byte ptr [rcx], al
		; If semaphore is still occupied by another thread - repeat
		test al, al
		jnz exchange_cycle

		; Ready - semaphore is locked by this thread

		ret

	semaphore_lock ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






