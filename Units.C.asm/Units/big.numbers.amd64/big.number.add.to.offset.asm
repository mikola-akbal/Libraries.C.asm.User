INCLUDE big.numbers.inc
INCLUDE Units\errors.amd64\errors.inc

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; bool big_number_add_to_offset(unsigned_big_number * number, const uint64 offset, const unsigned_big_number * add);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	message_out_of_buffer db "big_number_add_to_offset() - out of buffer", 0

	PUBLIC big_number_add_to_offset
	big_number_add_to_offset PROC

	IFDEF BIG_NUMBERS_PERFORMANCE_PROFILING

		; save parameters
		push rcx
		push rdx
		push r8
		; rax (begin) = time_stamp_counter()
		call time_stamp_counter
		; restore parameters
		pop r8
		pop rdx
		pop rcx
		; save begin to the stack
		push rax

	ENDIF

		; r10 = add->Length;
		mov r10, qword ptr unsigned_big_number.Length_[r8]
		; rax = add->Length + offset;
		mov rax, r10
		add rax, rdx
		; if(offset + add->Length > number->buffer_length) goto out_of_buffer
		cmp rax, qword ptr unsigned_big_number.buffer_length[rcx]
		ja out_of_buffer

		; r9 = base address of number->buffer
		mov r9, qword ptr unsigned_big_number.buffer[rcx]
		; r11 = base address of add->buffer
		mov r11, qword ptr unsigned_big_number.buffer[r8]

		; rax = offset * 8 (bytes)
		mov rax, rdx
		shl rax, 3
		; base address of number += offset * 8
		add r9, rax

		; rax = add->Length
		mov rax, r10
		; rax = add->Length * 8
		shl rax, 3
		; base addresses += add->Length * 8
		add r9, rax
		add r11, rax

		; r10 (negative incremental index) = (-1) * add->Length
		neg r10

		; if(add->Length == 0) goto success
		jz success

		; Initial setting for adc: CF = 0;
		clc

		;***************** main cycle ******************************

	main_cycle:

			; number->buffer[Length + negative index] += add->buffer[Length + negative index] + carry_flag;
			mov rax, qword ptr [r11 + r10 * 8]
			adc qword ptr [r9 + r10 * 8], rax
			; index++
			inc r10
			; if(index) goto main_cycle begin
			jnz main_cycle

		;************** main cycle - end ***************************

		; if(carry_flag == 0) goto length_of_changes
		jnc length_of_changes

			; r10 (incremental_index) = add->Length
			mov r10, qword ptr unsigned_big_number.Length_[r8]
			; incremental_index += offset
			add r10, rdx
			; r9 = base address of number->buffer
			mov r9, qword ptr unsigned_big_number.buffer[rcx]

		;**************** carry cycle ******************************

	carry_cycle:

			; if(index >= number->buffer_length) goto out_of_buffer
			cmp r10, qword ptr unsigned_big_number.buffer_length[rcx]
			jae out_of_buffer

			; if(++number->buffer[index]) goto length_of_changes
			inc qword ptr [r9 + r10 * 8]
			jnz length_of_changes
			; index++
			inc r10
			jmp carry_cycle

		;************* carry cycle - end ***************************

	length_of_changes:

		; r10 == 0 if it was main_cycle only, without carry_cycle
		; r10 > 0 if carry_cycle was, r10 = index of highest incremented segment

		; r11 - reassign for length_of_changes

		; if(r10) goto after_carry
		test r10, r10
		jnz after_carry

			; else - it was main_cycle only

			; length_of_changes = add->Length
			mov r11, qword ptr unsigned_big_number.Length_[r8]
			; length_of_changes += offset
			add r11, rdx
			jmp length_update

	after_carry:

		; r11 (length) = index of highest incremented segment
		mov r11, r10
		; length++
		inc r11

	length_update:

		; if(length <= number->Length) goto success
		cmp r11, qword ptr unsigned_big_number.Length_[rcx]
		jbe success

			; else { number->Length = length; }
			mov qword ptr unsigned_big_number.Length_[rcx], r11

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
		add qword ptr big_numbers_performance_add_to_offset, rcx

	ENDIF

		ret

	big_number_add_to_offset ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






