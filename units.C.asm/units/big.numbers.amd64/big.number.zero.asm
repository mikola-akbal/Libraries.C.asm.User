INCLUDE big.numbers.inc
INCLUDE units\strings.amd64\strings.inc

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; proc big_number_zero(unsigned_big_number * number);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC big_number_zero
	big_number_zero PROC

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

		; r8 = number->length
		mov r8, qword ptr unsigned_big_number.length_[rcx]

		; if(number->length == 0) goto exit
		test r8, r8
		jz exit

			; number->length = 0
			mov qword ptr unsigned_big_number.length_[rcx], 0

			; third_parameter = number->length (previous) * 8 (bytes)
			shl r8, 3
			; second_parameter = 0
			xor rdx, rdx
			; first_parameter = number->buffer
			mov rcx, qword ptr unsigned_big_number.buffer[rcx]

			; memset(number->buffer, 0, number->length * sizeof(uint64))
			call memset_wrapped

	exit:

	IFDEF BIG_NUMBERS_PERFORMANCE_PROFILING

		; rax (current) = time_stamp_counter()
		call time_stamp_counter
		; restore begin from the stack
		pop rcx
		; rax = current - begin
		sub rax, rcx
		; add to performance counter
		add qword ptr big_numbers_performance_zero_unsigned, rax

	ENDIF

		ret

	big_number_zero ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






