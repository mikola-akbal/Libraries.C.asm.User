INCLUDE big.numbers.inc
INCLUDE big.number.zero.inc
INCLUDE big.number.squeeze.length.inc
INCLUDE units\errors.amd64\errors.inc

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; bool big_number_square(const unsigned_big_number * number, unsigned_big_number * result);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	message_out_of_buffer db "big_number_square() - out of buffer", 0

	PUBLIC big_number_square
	big_number_square PROC

		; save non-volatile registers
		push r12
		push r14

		; r12 = number
		mov r12, rcx
		; r14 = result
		mov r14, rdx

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

		; r8 = base address of number->buffer
		mov r8, qword ptr unsigned_big_number.buffer[r12]
		; r9 = base address of result->buffer
		mov r9, qword ptr unsigned_big_number.buffer[r14]

		; r10 = number->length
		mov r10, qword ptr unsigned_big_number.length_[r12]

		; rcx = number->length
		mov rcx, r10
		; rcx *= 2
		shl rcx, 1

		; if(number->length * 2 > result->buffer_length) goto out_of_buffer
		cmp rcx, qword ptr unsigned_big_number.buffer_length[r14]
		ja out_of_buffer

		; rax = number->length
		mov rax, r10
		; rax *= 8 (count of bytes)
		shl rax, 3
		; base address of number += number->length * 8
		add r8, rax

		; To reduce number of instructions in second cycle, we use in result second index.
		; For this purpose we move pointer in result for the same count of bytes now
		; and we move it forward for 8 bytes in each iteration of first cycle.

		; base address of result += number->length * 8
		add r9, rax

		; r10 (first negative incremental index) = (-1) * number->length
		neg r10
		; if(number->length == 0) goto success
		jz success

		; result->length = number->length * 2; (previous max, with squeeze on finish)
		mov qword ptr unsigned_big_number.length_[r14], rcx

		;************************* first cycle *************************************

	first_cycle:

			; Multiplication on diagonal - add to result ONCE

			; rax = number->buffer[element by out-shifted base address and negative index * 8]
			mov rax, qword ptr [r8 + r10 * 8]
			; pair rdx:rax = number->buffer[first_index] * rax (number->buffer[first_index]); (square)
			mul qword ptr [r8 + r10 * 8]

			; result->buffer[result_index] += rax
			add qword ptr [r9 + r10 * 8], rax
			; result->buffer[result_index + 1] += rdx + carry_flag
			adc qword ptr [r9 + r10 * 8 + 8], rdx

			; if(carry_flag == 0) goto non_diagonal
			jnc non_diagonal

		;********************* fast carry - first **********************************

				; if(++result->buffer[result_index + 2]) goto non_diagonal
				inc qword ptr [r9 + r10 * 8 + 16]
				jnz non_diagonal

		;********************* fast carry - second *********************************

					; if(++result->buffer[result_index + 3]) goto non_diagonal
					inc qword ptr [r9 + r10 * 8 + 24]
					jnz non_diagonal

		;************** if more - carry cycle - first - rare ***********************

						; rcx = r10 (result index)
						mov rcx, r10
						; move index to next carry position
						add rcx, 4

	first_carry_cycle:

						; if(++result->buffer[carry_index]) goto non_diagonal
						inc qword ptr [r9 + rcx * 8]
						jnz non_diagonal
						; carry_index++
						inc rcx
						jmp first_carry_cycle

		;******************* carry cycle - first - end *****************************

	non_diagonal:

			; Multiplications out of diagonal - add to result TWICE

			; r11 (second negative incremental index) = r10 (first negative incremental index)
			mov r11, r10
			; r11++; (move to next out of diagonal)
			inc r11
			; if(index == 0) goto first_cycle_end; (last element has only diagonal multiplication)
			jz first_cycle_end

		;************************* second cycle ************************************

	second_cycle:

				; rax = number->buffer[element by out-shifted base address and negative index * 8]
				mov rax, qword ptr [r8 + r11 * 8]
				; pair rdx:rax = number->buffer[first_index] * rax (number->buffer[second_index])
				mul qword ptr [r8 + r10 * 8]

				; result->buffer[result_index] += rax
				add qword ptr [r9 + r11 * 8], rax
				; result->buffer[result_index + 1] += rdx + carry_flag
				adc qword ptr [r9 + r11 * 8 + 8], rdx

				; if(carry_flag == 0) goto second_add
				jnc second_add

		;********************* fast carry - first **********************************

					; if(++result->buffer[result_index + 2]) goto second_add
					inc qword ptr [r9 + r11 * 8 + 16]
					jnz second_add

		;********************* fast carry - second *********************************

						; if(++result->buffer[result_index + 3]) goto second_add
						inc qword ptr [r9 + r11 * 8 + 24]
						jnz second_add

		;************** if more - carry cycle - second - rare **********************

							; rcx = r11 (result index)
							mov rcx, r11
							; move index to next carry position
							add rcx, 4

	second_carry_cycle:

							; if(++result->buffer[carry_index]) goto second_add
							inc qword ptr [r9 + rcx * 8]
							jnz second_add
							; carry_index++
							inc rcx
							jmp second_carry_cycle

		;******************* carry cycle - second - end ****************************

	second_add:

				; result->buffer[result_index] += rax
				add qword ptr [r9 + r11 * 8], rax
				; result->buffer[result_index + 1] += rdx + carry_flag
				adc qword ptr [r9 + r11 * 8 + 8], rdx

				; if(carry_flag == 0) goto second_cycle_continue
				jnc second_cycle_continue

		;********************* fast carry - first **********************************

					; if(++result->buffer[result_index + 2]) goto second_cycle_continue
					inc qword ptr [r9 + r11 * 8 + 16]
					jnz second_cycle_continue

		;********************* fast carry - second *********************************

						; if(++result->buffer[result_index + 3]) goto second_cycle_continue
						inc qword ptr [r9 + r11 * 8 + 24]
						jnz second_cycle_continue

		;************** if more - carry cycle - third - rare ***********************

							; rcx = r11 (result index)
							mov rcx, r11
							; move index to next carry position
							add rcx, 4

	third_carry_cycle:

							; if(++result->buffer[carry_index]) goto second_cycle_continue
							inc qword ptr [r9 + rcx * 8]
							jnz second_cycle_continue
							; carry_index++
							inc rcx
							jmp third_carry_cycle

		;******************* carry cycle - third - end *****************************

	second_cycle_continue:

				; second_index++
				inc r11
				; if(second_index) goto second_cycle_begin
				jnz second_cycle

		;********************** second cycle - end *********************************

			; base address in result += 8 bytes (move for using second index for result)
			add r9, 8
			; first_index++
			inc r10
			; if(first_index) goto first_cycle begin
			jnz first_cycle

	first_cycle_end:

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
		add qword ptr big_numbers_performance_square, rcx

	ENDIF

		; restore non-volatile registers
		pop r14
		pop r12
		ret

	big_number_square ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






