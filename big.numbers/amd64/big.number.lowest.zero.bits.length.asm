INCLUDE big.numbers.inc

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; uint64 big_number_lowest_zero_bits_length(const unsigned_big_number * number);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC big_number_lowest_zero_bits_length
	big_number_lowest_zero_bits_length PROC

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

		; if(number->length == 0) goto exit with result in (rax == 0) already;
		test rax, rax
		jz exit

		; r8 = base address of number->buffer
		mov r8, qword ptr unsigned_big_number.buffer[rcx]
		; rax (index) = 0;
		xor rax, rax

		;********* find first non-zero element cycle **********

	find_non_zero_cycle:

			; r9 = next element (from beginning of buffer)
			mov r9, qword ptr [r8 + rax * 8]
			; if(element != 0) goto bit_scan
			test r9, r9
			jnz bit_scan
			; index++
			inc rax
			; goto find_non_zero_cycle begin
			jmp find_non_zero_cycle

		;****** find first non-zero element cycle - end *******

	bit_scan:

		; r10 = zero-based index of first set (1) bit - in forward scanning (from right to left) - in first non-zero element
		bsf r10, r9
		; rax = index * sizeof(uint64) * 8; (number of zero bits in previous elements)
		shl rax, 6
		; rax += count of zero bits in first non-zero element
		add rax, r10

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
		add qword ptr big_numbers_performance_lowest_zero_bits_length, rcx

	ENDIF

		ret

	big_number_lowest_zero_bits_length ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






