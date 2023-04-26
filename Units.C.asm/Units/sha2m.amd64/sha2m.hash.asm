INCLUDE Units\Cpuid.amd64\Cpuid.inc

; extern "C" proc sha2m_hash_sse2_sha(const byte * message, const uint Length, byte * hash);
EXTERN sha2m_hash_sse2_sha: PROC
; extern "C" proc sha2m_hash_common(const byte * message, const uint Length, byte * hash);
EXTERN sha2m_hash_common: PROC

_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; extern "C" proc sha2m_hash(const byte * message, const uint Length, byte * hash);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC sha2m_hash
	sha2m_hash PROC

		; if(Cpuid_Sse2_Sha) jump to call_sse2_sha
		mov al, byte ptr Cpuid_Sse2_Sha
		test al, al
		jnz call_sse2_sha

			; else - call common
			call sha2m_hash_common
			ret

	call_sse2_sha:

			call sha2m_hash_sse2_sha
			ret

	sha2m_hash ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






