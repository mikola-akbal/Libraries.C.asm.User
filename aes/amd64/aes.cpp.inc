; extern "C" const uint8 aes_substitute_box[256];
EXTERN aes_substitute_box: BYTE

; extern "C" const uint8 aes_inverse_substitute_box[256];
EXTERN aes_inverse_substitute_box: BYTE

; extern "C" const uint32 aes_round_constant[8];
EXTERN aes_round_constant: DWORD

; extern "C" const uint8 aes_multiply_by_2[256];
EXTERN aes_multiply_by_2: BYTE

; extern "C" const uint8 aes_multiply_by_3[256];
EXTERN aes_multiply_by_3: BYTE

; extern "C" const uint8 aes_multiply_by_9[256];
EXTERN aes_multiply_by_9: BYTE

; extern "C" const uint8 aes_multiply_by_11[256];
EXTERN aes_multiply_by_11: BYTE

; extern "C" const uint8 aes_multiply_by_13[256];
EXTERN aes_multiply_by_13: BYTE

; extern "C" const uint8 aes_multiply_by_14[256];
EXTERN aes_multiply_by_14: BYTE

; Define this if you need performance profiling of routines for this module
;AES_PERFORMANCE_PROFILING = 1

IFDEF AES_PERFORMANCE_PROFILING
	INCLUDE units\time.stamp.counter\amd64\time.stamp.counter.inc

	EXTERN aes_performance_random: QWORD
ENDIF
