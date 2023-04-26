#pragma once




#include "Generic.h"




extern "C"
proc
Cpuid_Get();




/// <summary>
/// Call it on application startup
/// </summary>
proc
Cpuid_initialize();




/// <summary>
/// Флаг, показывающий поддерживает ли процессор инструкцию "cpuid"
/// </summary>
/// 
/// <remarks>
/// "The ID flag (bit 21) in the EFLAGS register indicates support for the "cpuid" instruction.
/// If a software procedure can set and clear this flag, the processor executing the procedure
/// supports the "cpuid" instruction."
/// </remarks>
extern "C"
bool
Cpuid_Supported;




/// <summary>
/// AES-NI - AES New Instruction Set.
/// Proposed by Intel in March 2008.
/// Starting from Westmere microarchitecture - January 2010.
/// 
/// cpuid(eax = 1) = > ecx[bit 25] - AES - NI.
/// </summary>
extern "C" bool Cpuid_aes;




/// <summary>
/// cpuid(eax = 1) => edx[bit 4] - Time Stamp Counter
/// </summary>
extern "C" bool Cpuid_tsc;




/// <summary>
/// cpuid(eax = 1) => edx[bit 25] - SSE
/// </summary>
extern "C" bool Cpuid_sse;




/// <summary>
/// cpuid(eax = 1) => edx[bit 26] - SSE2
/// </summary>
extern "C" bool Cpuid_sse2;




/// <summary>
/// RDRAND - Intel on-chip hardware random number generator.
/// Ivy Bridge - 2012.
/// 
/// cpuid(eax = 1) = > ecx[bit 30] - RDRAND.
/// </summary>
extern "C" bool Cpuid_rdrand;




/// <summary>
/// POPCNT - Population count (number of bits set to 1).
/// Starting from Nehalem microarchitecture - November 2008.
/// 
/// cpuid(eax = 1) = > ecx[bit 23] - POPCNT.
/// </summary>
extern "C" bool Cpuid_popcnt;




/// <summary>
/// AVX - Advanced Vector Extensions.
/// Starting from Sandy Bridge microarchitecture - January 2011.
/// 
/// cpuid(eax = 1) = > ecx[bit 28] - AVX.
/// </summary>
extern "C" bool Cpuid_avx;




/// <summary>
/// Intel SHA extensions.
/// Introduced on Intel Goldmont microarchitecture.
/// Apollo Lake - April 2016.
/// Cannon Lake - May 2018.
/// 
/// cpuid(eax = 7, ecx = 0) = > ebx[bit 29] - SHA - NI.
/// </summary>
extern "C" bool Cpuid_sha;




/// <summary>
/// Intel Bit Manipulation Instructions.
/// Starting from Haswell microarchitecture - June 2013.
/// 
/// cpuid(eax = 7, ecx = 0) = > ebx[bit 3] - BMI1.
/// </summary>
extern "C" bool Cpuid_bmi1;




/// <summary>
/// Intel Bit Manipulation Instructions.
/// Starting from Haswell microarchitecture - June 2013.
/// 
/// cpuid(eax = 7, ecx = 0) = > ebx[bit 8] - BMI2.
/// </summary>
extern "C" bool Cpuid_bmi2;




/// <summary>
/// AVX512F - AVX-512 Foundation.
/// Proposed by Intel in July 2013.
/// Skylake microarchitecture - August 2015.
/// Xeon Phi x200 - June 2016.
/// 
/// cpuid(eax = 7, ecx = 0) = > ebx[bit 16] - AVX512F.
/// </summary>
extern "C" bool Cpuid_avx512f;




/// <summary>
/// Presence of combinations of specified extensions
/// </summary>
extern "C" bool Cpuid_sse2_aes;




/// <summary>
/// Presence of combinations of specified extensions
/// </summary>
extern "C" bool Cpuid_sse2_sha;
