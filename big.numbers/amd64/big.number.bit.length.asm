INCLUDE big.numbers.inc

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; uint64 big_number_bit_length(const unsigned_big_number * number);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC big_number_bit_length
	big_number_bit_length PROC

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

		; rax = number->length
		mov rax, qword ptr unsigned_big_number.length_[rcx]

		; if(number->length == 0) goto exit with result in (rax == 0) - already;
		test rax, rax
		jz exit

		; rax = number->length - 1; (index of last (non-zero) element)
		dec rax
		; r8 = base address of number->buffer;
		mov r8, qword ptr unsigned_big_number.buffer[rcx]
		; r9 = zero-based index of first set (1) bit - in reverse scanning (from left to right) - in last (non-zero) element
		bsr r9, qword ptr [r8 + rax * 8]
		; r9 = count of bits in last element
		inc r9
		; rax = (number->length - 1) * sizeof(uint64) * 8; (number of bits in previous elements)
		shl rax, 6
		; rax += count of bits in last element
		add rax, r9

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
		add qword ptr big_numbers_performance_bit_length, rcx

	ENDIF

		ret

	big_number_bit_length ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






