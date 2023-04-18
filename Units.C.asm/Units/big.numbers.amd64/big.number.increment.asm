INCLUDE big.numbers.inc
INCLUDE units\errors.amd64\errors.inc

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; bool big_number_increment(unsigned_big_number * number);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	message_out_of_buffer db "big_number_increment() - out of buffer", 0

	PUBLIC big_number_increment
	big_number_increment PROC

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

		; rdx(index) = 0
		xor rdx, rdx

		; r8 = base address of number->buffer
		mov r8, qword ptr unsigned_big_number.buffer[rcx]

		;***************** increment cycle ******************************

	increment_cycle:

			; if(index >= number->buffer_length) goto out_of_buffer
			cmp rdx, qword ptr unsigned_big_number.buffer_length[rcx]
			jae out_of_buffer

			; if(++number->buffer[index]) goto done
			inc qword ptr [r8 + rdx * 8]
			jnz done

			inc rdx
			jmp increment_cycle

		;************** increment cycle - end ***************************

	done:

		; if(index < number->Length) goto success
		cmp rdx, qword ptr unsigned_big_number.Length_[rcx]
		jb success

			; else { number->Length = index + 1; }
			inc rdx
			mov qword ptr unsigned_big_number.Length_[rcx], rdx

	success:

		; result = true
		mov al, 1
		jmp exit

	out_of_buffer:

		; first_argument = "message"
		lea rcx, message_out_of_buffer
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
		add qword ptr big_numbers_performance_increment, rcx

	ENDIF

		ret

	big_number_increment ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






