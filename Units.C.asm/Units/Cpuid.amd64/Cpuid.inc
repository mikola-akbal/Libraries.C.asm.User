; extern "C" bool Cpuid_Supported;
EXTERN Cpuid_Supported: BYTE

; extern "C" bool Cpuid_aes;
EXTERN Cpuid_aes: BYTE

; extern "C" bool Cpuid_tsc;
EXTERN Cpuid_tsc: BYTE

; extern "C" bool Cpuid_sse;
EXTERN Cpuid_sse: BYTE

; extern "C" bool Cpuid_sse2;
EXTERN Cpuid_sse2: BYTE

; extern "C" bool Cpuid_rdrand;
EXTERN Cpuid_rdrand: BYTE

; extern "C" bool Cpuid_popcnt;
EXTERN Cpuid_popcnt: BYTE

; extern "C" bool Cpuid_avx;
EXTERN Cpuid_avx: BYTE

; extern "C" bool Cpuid_sha;
EXTERN Cpuid_sha: BYTE

; extern "C" bool Cpuid_bmi1;
EXTERN Cpuid_bmi1: BYTE

; extern "C" bool Cpuid_bmi2;
EXTERN Cpuid_bmi2: BYTE

; extern "C" bool Cpuid_avx512f;
EXTERN Cpuid_avx512f: BYTE




; Presence of combinations of specified extensions

; extern "C" bool Cpuid_sse2_aes;
EXTERN Cpuid_sse2_aes: BYTE

; extern "C" bool Cpuid_sse2_sha;
EXTERN Cpuid_sse2_sha: BYTE
