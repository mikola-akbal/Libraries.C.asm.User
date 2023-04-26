INCLUDE big.numbers.inc
INCLUDE big.number.squeeze.length.inc
INCLUDE Units\errors.amd64\errors.inc

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; bool big_number_decrement(unsigned_big_number * number);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	message_downflow db "big_number_decrement() - downflow", 0

	PUBLIC big_number_decrement
	big_number_decrement PROC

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

		; if(!number->Length) goto downflow
		cmp qword ptr unsigned_big_number.Length_[rcx], 0
		jz downflow

		; rdx(index) = 0
		xor rdx, rdx

		; r8 = base address of number->buffer
		mov r8, qword ptr unsigned_big_number.buffer[rcx]

		;**************** decrement cycle ******************************

	decrement_cycle:

			; if(--number->buffer[index] != ~(0)) goto done
			dec qword ptr [r8 + rdx * 8]
			cmp qword ptr [r8 + rdx * 8], not 0
			jnz done

			inc rdx
			jmp decrement_cycle

		;************* decrement cycle - end ***************************

	done:

		; big_number_squeeze_length(number)
		call big_number_squeeze_length
		; result = true
		mov al, 1
		jmp exit

	downflow:

		; first_argument = "message"
		lea rcx, message_downflow
		call error_wrapped

		; result = false
		xor al, al

	exit:

	IFDEF BIG_NUMBERS_PERFORMANCE_PROFILING

		; save return result to the stack
		push rax
		; rax (current) = time_stamp_counter()
		call time_stamp_counter
		; move current to rcx
		mov rcx, rax
		; restore return result from the stack
		pop rax
		; restore begin from the stack
		pop rdx
		; rcx = current - begin
		sub rcx, rdx
		; add to performance counter
		add qword ptr big_numbers_performance_decrement, rcx

	ENDIF

		ret

	big_number_decrement ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






