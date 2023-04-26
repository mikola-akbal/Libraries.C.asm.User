INCLUDE Units\Cpuid.amd64\Cpuid.inc

; extern "C" proc aes_decrypt_random_delta_sse2_aes(const byte * initial, byte * message, const uint count, const byte * inverse_expansion);
EXTERN aes_decrypt_random_delta_sse2_aes: PROC
; extern "C" proc aes_decrypt_random_delta_common(const byte * initial, byte * message, const uint count, const byte * inverse_expansion);
EXTERN aes_decrypt_random_delta_common: PROC

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; extern "C" proc aes_decrypt_random_delta(const byte * initial, byte * message, const uint count, const byte * inverse_expansion);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC aes_decrypt_random_delta
	aes_decrypt_random_delta PROC

		; if(Cpuid_Sse2_Aes) jump to call_sse2_aes
		mov al, byte ptr Cpuid_Sse2_Aes
		test al, al
		jnz call_sse2_aes

			; else - call common
			call aes_decrypt_random_delta_common
			ret

	call_sse2_aes:

		call aes_decrypt_random_delta_sse2_aes
		ret

	aes_decrypt_random_delta ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






