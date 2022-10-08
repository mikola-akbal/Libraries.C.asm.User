INCLUDE big.numbers.inc
INCLUDE big.number.squeeze.length.inc
INCLUDE units\errors\amd64\errors.inc

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; bool big_number_subtract(unsigned_big_number * number, const unsigned_big_number * subtract);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	message_downflow db "big_number_subtract() - downflow", 0

	PUBLIC big_number_subtract
	big_number_subtract PROC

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

		; rax = subtract->length
		mov rax, qword ptr unsigned_big_number.length_[rdx]
		; if(subtract->length > number->length) goto downflow
		cmp rax, qword ptr unsigned_big_number.length_[rcx]
		ja downflow

		; r8 = base address of number->buffer
		mov r8, qword ptr unsigned_big_number.buffer[rcx]
		; r9 = base address of subtract->buffer
		mov r9, qword ptr unsigned_big_number.buffer[rdx]

		; r10 (negative incremental index) = (-1) * subtract->length
		mov r10, rax
		neg r10

		; rax = subtract->length * 8
		shl rax, 3
		; base adresses += subtract->length * 8
		add r8, rax
		add r9, rax

		; Initial setting: CF = 0; ZF - according to value
		test r10, r10
		; if(index (subtract->length) == 0) goto success
		jz success

		;***************** main cycle *******************

	main_cycle:

			; number->buffer[length + negative index] -= add->buffer[length + negative index] + carry_flag
			mov rax, qword ptr [r9 + r10 * 8]
			sbb qword ptr [r8 + r10 * 8], rax
			; index++
			inc r10
			jnz main_cycle

		;************** main cycle - end ****************

		; if(carry_flag == 0) goto length_of_changes
		jnc length_of_changes

			; r10 (incremental index) = subtract->length
			mov r10, qword ptr unsigned_big_number.length_[rdx]
			; r8 = base address of number->buffer
			mov r8, qword ptr unsigned_big_number.buffer[rcx]

		;**************** carry cycle *******************

	carry_cycle:

				; if(index >= number->length) goto out_of_buffer
				cmp r10, qword ptr unsigned_big_number.length_[rcx]
				jae downflow

				; if(--number->buffer[index] != ~0) goto length_of_changes
				dec qword ptr [r8 + r10 * 8]
				cmp qword ptr [r8 + r10 * 8], not 0
				jnz length_of_changes
				; index++
				inc r10
				jmp carry_cycle

		;************* carry cycle - end ****************

	length_of_changes:

		; r10 - length of changes to number

		; if(r10) goto after_carry_cycle
		test r10, r10
		jnz after_carry

			; else r10 = subtract->length
			mov r10, qword ptr unsigned_big_number.length_[rdx]
			jmp length_update

	after_carry:

		; length = index + 1
		inc r10

	length_update:

		; if(length < number->length) goto success
		cmp r10, qword ptr unsigned_big_number.length_[rcx]
		jb success

			; else big_number_squeeze_length(number)
			call big_number_squeeze_length

	success:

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
		add qword ptr big_numbers_performance_subtract, rcx

	ENDIF

		ret

	big_number_subtract ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






