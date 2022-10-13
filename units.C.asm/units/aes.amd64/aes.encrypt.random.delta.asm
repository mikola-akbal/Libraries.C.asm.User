INCLUDE units\cpuid.amd64\cpuid.inc

; extern "C" proc aes_encrypt_random_delta_sse2_aes(byte * initial, byte * message, const uint count, const byte * expansion);
EXTERN aes_encrypt_random_delta_sse2_aes: PROC
; extern "C" proc aes_encrypt_random_delta_common(byte * initial, byte * message, const uint count, const byte * expansion);
EXTERN aes_encrypt_random_delta_common: PROC

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; extern "C" proc aes_encrypt_random_delta(byte * initial, byte * message, const uint count, const byte * expansion);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC aes_encrypt_random_delta
	aes_encrypt_random_delta PROC

		; if(cpuid_sse2_aes) jump to call_sse2_aes
		mov al, byte ptr cpuid_sse2_aes
		test al, al
		jnz call_sse2_aes

			; else - call common
			call aes_encrypt_random_delta_common
			ret

	call_sse2_aes:

			call aes_encrypt_random_delta_sse2_aes
			ret

	aes_encrypt_random_delta ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






