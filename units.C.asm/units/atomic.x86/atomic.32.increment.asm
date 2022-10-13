.model flat

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; uint32 atomic_32_increment(uint32 * variable);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC _atomic_32_increment
	_atomic_32_increment PROC

		; eax = increment value
		mov eax, 1
		; ecx = variable
		mov ecx, dword ptr [esp + 4]
		; Atomic exchange and add:
		;  1) variable <=> eax - (*variable == 1), (eax = initial value of variable)
		;  2) *variable += eax - resulting value in variable is (initial + 1)
		lock xadd dword ptr [ecx], eax
		; Ready - eax contains initial value of variable
		ret

	_atomic_32_increment ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






