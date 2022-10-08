INCLUDE units\cpuid\amd64\cpuid.inc

; proc aes_key_expansion_sse2_aes(const byte * key, byte * expansion, byte * inverse_expansion);
EXTERN aes_key_expansion_sse2_aes: PROC
; proc aes_key_expansion_common(const byte * key, byte * expansion, byte * inverse_expansion);
EXTERN aes_key_expansion_common: PROC

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; proc aes_key_expansion(const byte * key, byte * expansion, byte * inverse_expansion);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC aes_key_expansion
	aes_key_expansion PROC

		; if(!cpuid_sse2_aes) jump to call_common
		mov al, byte ptr cpuid_sse2_aes
		test al, al
		jz call_common

			call aes_key_expansion_sse2_aes
			ret

	call_common:

		call aes_key_expansion_common
		ret

	aes_key_expansion ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






