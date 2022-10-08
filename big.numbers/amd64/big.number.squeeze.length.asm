INCLUDE big.numbers.inc

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; proc big_number_squeeze_length(unsigned_big_number * number);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC big_number_squeeze_length
	big_number_squeeze_length PROC

	IFDEF BIG_NUMBERS_PERFORMANCE_PROFILING

		; save parameter
		push rcx
		; rax (begin) = time_stamp_counter()
		call time_stamp_counter
		; restore parameter
		pop rcx
		; save begin to the stack
		push rax

	ENDIF

		; rdx = number->length
		mov rdx, qword ptr unsigned_big_number.length_[rcx]
		; r8 = base address of number->buffer
		mov r8, qword ptr unsigned_big_number.buffer[rcx]

		; ******************* squeeze cycle ****************************

	squeeze_cycle:

			; if(length == 0) goto done
			test rdx, rdx
			jz done

			; index = length - 1
			mov rax, rdx
			dec rax
			; if(element) goto done
			cmp qword ptr [r8 + rax * 8], 0
			jnz done

			; else { length--; goto cycle_begin; }
			dec rdx
			jmp squeeze_cycle

		; **************** squeeze cycle - end *************************

	done:

		; number->length = rdx
		mov qword ptr unsigned_big_number.length_[rcx], rdx

	exit:

	IFDEF BIG_NUMBERS_PERFORMANCE_PROFILING

		; rax (current) = time_stamp_counter()
		call time_stamp_counter
		; restore begin from the stack
		pop rcx
		; rax = current - begin
		sub rax, rcx
		; add to performance counter
		add qword ptr big_numbers_performance_squeeze_length, rax

	ENDIF

		ret

	big_number_squeeze_length ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






