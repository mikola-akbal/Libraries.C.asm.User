INCLUDE big.numbers.inc
INCLUDE big.number.zero.inc
INCLUDE big.number.squeeze.length.inc
INCLUDE units\errors.amd64\errors.inc
INCLUDE units\strings.amd64\strings.inc

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; bool big_number_shift_right(const unsigned_big_number * number, const uint64 shift, unsigned_big_number * result);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	message_buffer_too_small db "big_number_shift_right() - result buffer is too small", 0

	PUBLIC big_number_shift_right
	big_number_shift_right PROC

		; save non-volatile registers
		push r12
		push r13
		push r14
		push rbx

		; r12 = number
		mov r12, rcx
		; r13 = shift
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

		; divider = 8
		mov rcx, 8
		; high 64 bits of dividend = 0
		xor rdx, rdx
		; low 64 bits of dividend = shift
		mov rax, r13
		; pair rdx:rax (128-bit dividend) / 8 bit); result: rax = quotient, rdx = residue.
		; rax == quotient == byte_shift (shift / 8); rdx == residue == bit_shift (shift % 8);
		div rcx

		; r13 - reassign for byte_shift

		; r13 = byte_shift
		mov r13, rax

		; bl = bit_shift (residue == (shift % 8) == number 0...7)
		mov bl, dl

		; r11 = number->Length
		mov r11, qword ptr unsigned_big_number.Length_[r12]
		; r11 *= 8 (count of bytes)
		shl r11, 3

		; if(number->Length == 0) goto success
		jz success

		; if(byte_shift >= number->Length * 8) goto success; (all data is shifted out - nothing to do)
		cmp r13, r11
		jae success

		; r11 - reassign for length of data to shift (possibly with additional bit-shift in range 1...7 bits)

		; r11 (length) = (number->Length * 8) - byte_shift
		sub r11, r13

		; rax = result->buffer_length
		mov rax, qword ptr unsigned_big_number.buffer_length[r14]
		; rax *= 8 (count of bytes in result buffer)
		shl rax, 3

		; if(result->buffer_length * 8 < length) goto buffer_too_small
		cmp rax, r11
		jb buffer_too_small

		; set length of result - with squeeze on finish

		; rax = length
		mov rax, r11
		; rax /= 8 (count of segments)
		shr rax, 3
		; result->Length = rax
		mov qword ptr unsigned_big_number.Length_[r14], rax

		; if(length % 8 == 0) goto jump_over_length_increment
		test r11, 7
		jz jump_over_length_increment

			; result->Length++
			inc qword ptr unsigned_big_number.Length_[r14]

	jump_over_length_increment:

		; if(bit_shift != 0) goto with_bit_shift
		test bl, bl
		jnz with_bit_shift

			; here - (bit_shift == 0) - simply memcpy it to result

			; first_argument = result->buffer
			mov rcx, qword ptr unsigned_big_number.buffer[r14]
			; second_argument = (byte *)number->buffer + byte_shift
			mov rdx, qword ptr unsigned_big_number.buffer[r12]
			add rdx, r13
			; third_argument = length
			mov r8, r11
			; memcpy(result->buffer, (byte *)number->buffer + byte_shift, length)
			call memcpy_wrapped

			; goto squeeze_length
			jmp squeeze_length

	with_bit_shift:

		; divider = 7 bytes
		mov rcx, 7
		; high 64 bits of dividend = 0
		xor rdx, rdx
		; low 64 bits of dividend = length
		mov rax, r11
		; pair rdx:rax (128-bit dividend) / rcx (divider == 7 bytes); result: rax = quotient (length / 7), rdx = residue (length % 7)
		div rcx

		; r10 (segment_count) = quotient (length / 7)
		mov r10, rax

		; if(length % 7 == 0) goto jump_over_segment_count_increment
		test rdx, rdx
		jz jump_over_segment_count_increment

			; segment_count++
			inc r10

	jump_over_segment_count_increment:

		; r8 = base address of number->buffer
		mov r8, qword ptr unsigned_big_number.buffer[r12]
		; r8 += byte_shift; (base address shifted to byte_shift)
		add r8, r13

		; r9 = base address of result->buffer
		mov r9, qword ptr unsigned_big_number.buffer[r14]

		; cl = bit_shift (count register for shr)
		mov cl, bl

		; segment_count--; (last segment - by bytes)
		dec r10

		; if(segment_count == 0) goto last_by_bytes
		jz last_by_bytes

		; multiplier = 7 (segment step)
		mov rax, 7
		; pair rdx:rax (segments_length) = 7 * segment_count
		mul r10

		; we take here only low part of result in rax - it will play when segment_count < 2.6 * 10^18
		; in the reality it will be OK always - typical count of segments is hundred(s)
		; for example, with RSA key length 4096 bit, segment_count is 72.

		; r8 += segments_length; (move number base address right after working interval)
		add r8, rax
		; r9 += segments_length; (the same for result)
		add r9, rax

		; r10 - reassign for segments_length

		; r10 = segments_length
		mov r10, rax

		; rax (negative offset to segment) = (-1) * segments_length
		neg rax

		; ************************ segment cycle ************************************

			; нахлёст последним байтом 8-байтного слова позволяет произвести смещение
			; основного объёма в быстром цикле. поскольку сдвиг вправо, - движемся от
			; младших сегментов к старшим.

	segment_cycle:

			; rdx = number->buffer[out-shifted base address + negative offset]
			mov rdx, qword ptr [r8 + rax]
			; rdx >>= bit_shift
			shr rdx, cl
			; result->buffer[current] = rdx
			mov qword ptr [r9 + rax], rdx

			; segment_offset += 7 bytes (move to next segment)
			add rax, 7
			; if(segment_offset) goto segment_cycle
			jnz segment_cycle

		; ********************* segment cycle - end *********************************

	last_by_bytes:

		; bh (complement_shift) = 8 - bit_shift
		mov bh, 8
		sub bh, bl
		; dl (mask) = 0xFF >> bit_shift
		mov dl, 255
		shr dl, cl

		; r11 - reassign for last_bytes

		; r11 (last_bytes) = length - segments_length
		sub r11, r10

		; r10 - reassign for zero-based index

		; index = 0
		xor r10, r10

		; ************************ by bytes cycle ***************************************

	by_bytes_cycle:

			; al (current_byte) = number->buffer[current byte]
			mov al, byte ptr [r8 + r10]
			; cl = bit_shift (count register)
			mov cl, bl
			; current_byte >>= bit_shift
			shr al, cl
			; result->buffer[current byte] = al
			mov byte ptr [r9 + r10], al

			; if(index == 0) goto jump_over_previous_byte
			test r10, r10
			jz jump_over_previous_byte

				; al (current_byte) = number->buffer[current byte]
				mov al, byte ptr [r8 + r10]
				; cl = complement_shift (count register)
				mov cl, bh
				; current_byte <<= complement_shift
				shl al, cl

				; cl (previous_byte) = result->buffer[previous]
				mov cl, byte ptr [r9 + r10 - 1]
				; previous_byte &= mask
				and cl, dl
				; previous_byte |= current_byte << complement_shift
				or cl, al
				; result->buffer[previous] = masked addition
				mov byte ptr [r9 + r10 - 1], cl

	jump_over_previous_byte:

			; index++
			inc r10
			; if(index < last_bytes) goto by_bytes_cycle
			cmp r10, r11
			jb by_bytes_cycle

		; ********************* by bytes cycle - end ************************************

	squeeze_length:

		; first_argument = result
		mov rcx, r14
		; big_number_squeeze_length(result)
		call big_number_squeeze_length

	success:

		; result = true
		mov al, 1
		; goto exit
		jmp exit

	buffer_too_small:

		; first_argument = "message"
		lea rcx, message_buffer_too_small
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
		add qword ptr big_numbers_performance_shift_right, rcx

	ENDIF

		; restore non-volatile registers
		pop rbx
		pop r14
		pop r13
		pop r12
		ret

	big_number_shift_right ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






