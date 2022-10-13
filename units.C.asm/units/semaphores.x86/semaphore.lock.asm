.model flat

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; proc semaphore_lock(byte * semaphore);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC _semaphore_lock
	_semaphore_lock PROC

		; al = marker of locked semaphore
		mov al, 1
		; ecx = semaphore
		mov ecx, dword ptr [esp + 4]

	exchange_cycle:

		; Atomic exchange : semaphore <=> al (signal LOCK# is generated automatically for this instruction)
		xchg byte ptr [ecx], al
		; If semaphore is still occupied by another thread - repeat
		test al, al
		jnz exchange_cycle

		; Ready - semaphore is locked by this thread

		ret

	_semaphore_lock ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






