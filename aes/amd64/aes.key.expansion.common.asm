INCLUDE aes.cpp.inc
INCLUDE aes.substitute.uint32.inc
INCLUDE aes.inverse.mix.columns.inc

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; proc aes_key_expansion_common(const byte * key, byte * expansion, byte * inverse_expansion);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC aes_key_expansion_common
	aes_key_expansion_common PROC

		; save non-volatile registers
		push r12
		push r14
		push r15
		push rsi
		push rdi

		; r15 = inverse_expansion
		mov r15, r8

		; rsi = key
		mov rsi, rcx
		; rdi = expansion
		mov rdi, rdx

		; first 32 bytes of expansion - is copy of key
		mov rcx, 4
		rep movsq

		; rdi - assign for expansion, restore after "rep movs"
		sub rdi, 32

		; r14 = assign for base address of array "const uint32 aes_round_constant[8]"
		lea r14, aes_round_constant

		; for(uint64 index = 8; index < 60; index++) {}

		; r12 (index) = 8
		mov r12, 8

		; ************************* expansion cycle ****************************************

	expansion_cycle:

			; uint32 temp = ((uint32 *)expansion)[index - 1];
			mov eax, dword ptr [rdi + r12 * 4 - 4]

			; r10 = index % 8
			mov r10, r12
			and r10, 7

			; if(index % 8 != 0) goto jump_over_index_mod_8_equal_0
			jnz jump_over_index_mod_8_equal_0

				; if(index % 8 == 0) {}

				; temp = aes_rotate_uint32(temp)
				ror eax, 8
				; temp = aes_substitute_uint32(temp)
				mov ecx, eax
				call aes_substitute_uint32
				; rdx = index / 8
				mov rdx, r12
				shr rdx, 3
				; temp ^= aes_round_constant[index / 8];
				xor eax, dword ptr [r14 + rdx * 4]
				; goto out_of_branching
				jmp out_of_branching

	jump_over_index_mod_8_equal_0:

			; if(index % 8 != 4) goto out_of_branching
			cmp r10, 4
			jne out_of_branching

				; else if(index % 8 == 4) {}

				; temp = aes_substitute_uint32(temp);
				mov ecx, eax
				call aes_substitute_uint32

	out_of_branching:

			; temp ^= ((uint32 *)expansion)[index - 8];
			xor eax, dword ptr [rdi + r12 * 4 - 32]
			; ((uint32 *)expansion)[index] = temp;
			mov dword ptr [rdi + r12 * 4], eax

			; index++
			inc r12
			; if(index < 60) goto expansion_cycle
			cmp r12, 60
			jb expansion_cycle

		; ********************** expansion cycle - end *************************************

		; rsi - assign for round_key_pointer in expansion

		; rsi = expansion + 14 * 16 (pointer to round 14 key)
		mov rsi, rdi
		add rsi, 14 * 16

		; rdi - reassign for round_key_pointer in inverse_expansion

		; rdi = inverse_expansion (pointer to round 0 key)
		mov rdi, r15

		; inverse_expansion_16_bytes[0] = expansion_16_bytes[14]
		mov rcx, 2
		rep movsq

		; for(round = 1, 2, to 13) inverse_expansion_16_bytes[round] = InvMixColumns (expansion_16_bytes[14 - round])

		; r12 (round) = 1
		mov r12, 1

		; rsi - move pointer to round 13 key in expansion, -16 bytes additionally because of moving rsi by "rep movs"
		sub rsi, 32
		; rdi - pointer to round 1 key in inverse_expansion is already moved by "rep movs"

		;************************* rounds cycle *************************************

	rounds_cycle:

			; inverse_expansion_16_bytes[round] = expansion_16_bytes[14 - round]
			mov rcx, 2
			rep movsq

			; rcx (argument) = round_key_pointer
			mov rcx, rdi
			; restore to current round key after moving rdi by "rep movs"
			sub rcx, 16
			; aes_inverse_mix_columns(inverse_expansion + 16 * round);
			call aes_inverse_mix_columns

			; round++
			inc r12
			; move pointer to previous round key in expansion, -16 bytes additionally because of moving rsi by "rep movs"
			sub rsi, 32
			; rdi - pointer to next round key in inverse_expansion is already moved by "rep movs"

			; if(round <= 13) goto rounds_cycle
			cmp r12, 13
			jbe rounds_cycle

		;********************** rounds cycle - end **********************************

		; inverse_expansion_16_bytes[14] = expansion_16_bytes[0]
		mov rcx, 2
		rep movsq

		; restore non-volatile registers
		pop rdi
		pop rsi
		pop r15
		pop r14
		pop r12

		ret

	aes_key_expansion_common ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






