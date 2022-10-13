INCLUDE big.numbers.inc

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; int64 big_number_compare(const unsigned_big_number * first, const unsigned_big_number * second);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC big_number_compare
	big_number_compare PROC

		; save non-volatile registers
		push rdi
		push rsi
		; save rflags - because of DF
		pushfq

	IFDEF BIG_NUMBERS_PERFORMANCE_PROFILING

		; save parameters
		push rcx
		push rdx
		; rax (begin) = time_stamp_counter()
		call time_stamp_counter
		; restore parameters
		pop rdx
		pop rcx
		; save begin to the stack
		push rax

	ENDIF

		; r10 (first_length) = first->length
		mov r10, qword ptr unsigned_big_number.length_[rcx]

		; compare: first_length, second->length
		cmp r10, qword ptr unsigned_big_number.length_[rdx]

		; if(first_length > second->length) goto greater
		ja greater

		; if(first_length < second->length) goto less
		jb less

		; r10 - length == first_length == second_length

		; if(length == 0) goto equal
		test r10, r10
		jz equal

		; lengthes are equal - compare by segments from high to low

		; rsi = first->buffer
		mov rsi, qword ptr unsigned_big_number.buffer[rcx]
		; rdi = second->buffer
		mov rdi, qword ptr unsigned_big_number.buffer[rdx]

		; rax (offset_to_last) = length
		mov rax, r10
		; offset_to_last--
		dec rax
		; offset_to_last *= 8 (count of bytes)
		shl rax, 3

		; rsi += offset_to_last
		add rsi, rax
		; rdi += offset_to_last
		add rdi, rax

		; DF = 1 (decrement of index registers)
		std
		; rcx (count register for rep) = length
		mov rcx, r10

		; repeat "cmp qword ptr [rsi(--8bytes)], qword ptr [rdi(--8bytes)]" rcx times or until non-equal elements found
		repe cmpsq

		; if(last_in_first > last_in_second) goto greater
		ja greater

		; if(last_in_first < last_in_second) goto less
		jb less

		; else - they are equal!
		jmp equal

	greater:

		; result = (+1)
		mov rax, 1
		jmp exit

	less:

		; result = (-1)
		mov rax, not 0
		jmp exit

	equal:

		; result = (0)
		xor rax, rax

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
		add qword ptr big_numbers_performance_compare, rcx

	ENDIF

		; restore rflags
		popfq
		; restore non-volatile registers
		pop rsi
		pop rdi
		ret

	big_number_compare ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






