INCLUDE big.numbers.inc
INCLUDE big.number.zero.inc
INCLUDE big.number.squeeze.length.inc
INCLUDE units\errors.amd64\errors.inc

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; bool big_number_multiplicate_simple(const unsigned_big_number * first, const unsigned_big_number * second, unsigned_big_number * result);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	message_out_of_buffer db "big_number_multiplicate_simple() - out of buffer", 0

	PUBLIC big_number_multiplicate_simple
	big_number_multiplicate_simple PROC

		; save non-volatile registers
		push r12
		push r13
		push r14

		; r12 = first
		mov r12, rcx
		; r13 = second
		mov r13, rdx
		; r14 = result
		mov r14, r8

	IFDEF BIG_NUMBERS_PERFORMANCE_PROFILING

		; rax (begin) = time_stamp_counter()
		call time_stamp_counter
		; save begin to the stack
		push rax

	ENDIF

		; first_argument = result
		mov rcx, r14
		; big_number_zero(result)
		call big_number_zero

		; r8 = base address of first->buffer
		mov r8, qword ptr unsigned_big_number.buffer[r12]
		; r9 = base address of second->buffer
		mov r9, qword ptr unsigned_big_number.buffer[r13]

		; r10 = first->length
		mov r10, qword ptr unsigned_big_number.length_[r12]
		; rcx = second->length
		mov rcx, qword ptr unsigned_big_number.length_[r13]

		; r12 - reassign for base address of result->buffer

		; r12 = base address of result->buffer
		mov r12, qword ptr unsigned_big_number.buffer[r14]

		; rdx = first->length + second->length
		mov rdx, r10
		add rdx, rcx

		; if(first->length + second->length > result->buffer_length) goto out_of_buffer
		cmp rdx, qword ptr unsigned_big_number.buffer_length[r14]
		ja out_of_buffer

		; rax = first->length
		mov rax, r10
		; rax *= 8
		shl rax, 3
		; base address of first += first->length * 8
		add r8, rax

		; To reduce number of instructions in second cycle, we use in result index of second.
		; For this purpose we move base pointer in result forward for 8 bytes in each iteration of first cycle.

		; Second cycle is realized by "loop" instruction. rcx - positive index. r10 - negative index of first cycle.

		; r10 (negative incremental index in first) = (-1) * first->length
		neg r10
		; if(first->length == 0) goto success
		jz success

		; if(second->length == 0) goto success
		test rcx, rcx
		jz success

		; result->length = first->length + second->length; (previous max, with squeeze on finish)
		mov qword ptr unsigned_big_number.length_[r14], rdx

		; r11 (store for initial rcx) = rcx
		mov r11, rcx

		;************************* first cycle *************************************

	first_cycle:

			; rcx (second negative incremental index) = initial value from r11
			mov rcx, r11

		;************************* second cycle ************************************

	second_cycle:

				; rax = second->buffer[element by base address and length_index * 8]
				mov rax, qword ptr [r9 + rcx * 8 - 8]
				; pair rdx:rax = first->buffer[first_index] * rax (second->buffer[second_index]);
				mul qword ptr [r8 + r10 * 8]

				; result->buffer[result_index] += rax;
				add qword ptr [r12 + rcx * 8 - 8], rax
				; result->buffer[result_index + 1] += rdx + carry_flag;
				adc qword ptr [r12 + rcx * 8], rdx

				; if(carry_flag == 0) goto second_cycle_continue;
				jnc second_cycle_continue

		;********************* fast carry - first **********************************

					; if(++result->buffer[result_index + 2]) goto second_cycle_continue
					inc qword ptr [r12 + rcx * 8 + 8]
					jnz second_cycle_continue

		;********************* fast carry - second *********************************

						; if(++result->buffer[result_index + 3]) goto second_cycle_continue
						inc qword ptr [r12 + rcx * 8 + 16]
						jnz second_cycle_continue

		;***************** if more - carry cycle - rare ****************************

							; rdx = rcx (result index)
							mov rdx, rcx
							; move index to next carry position
							add rdx, 3

	carry_cycle:

							; if(++result->buffer[carry_index]) goto second_cycle_continue
							inc qword ptr [r12 + rdx * 8]
							jnz second_cycle_continue
							; carry_index++
							inc rdx
							jmp carry_cycle

		;********************** carry cycle - end **********************************

	second_cycle_continue:

				; jump to second_cycle while(--rcx);
				loop second_cycle

		;********************** second cycle - end *********************************

			; base address in result += 8 bytes (move for using second index for result)
			add r12, 8
			; first_index++
			inc r10
			; if(first_index) goto first_cycle_begin
			jnz first_cycle

		;********************** first cycle - end **********************************

		; first_argument = result
		mov rcx, r14
		; big_number_squeeze_length(result)
		call big_number_squeeze_length

	success:

		; result = true
		mov al, 1
		; goto exit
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
		add qword ptr big_numbers_performance_multiplicate_simple, rcx

	ENDIF

		; restore non-volatile registers
		pop r14
		pop r13
		pop r12
		ret

	big_number_multiplicate_simple ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






