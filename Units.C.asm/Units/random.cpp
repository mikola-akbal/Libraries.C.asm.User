namespace Framework
{
	#ifndef Stdlib_H

		#define Stdlib_H

		/* rand_s depends on the RtlGenRandom API, which is only available in Windows XP and later. */
		#define _CRT_RAND_S

		#include <stdlib.h>

	#endif
}




#include ".\Generic.h"
#include ".\errors.h"
#include ".\time.stamp.counter.h"
#include ".\random.h"
#include ".\cpuid.h"




proc
random_initialize()
{
	Framework::srand((unsigned int)time_stamp_counter());
}




extern "C"
uint64
random_residue()
{
	uint64 result;

	uint32 half;

	if(Framework::rand_s(&half))
	{
		error_errno();

		error("random_residue() - error in Framework::rand_s()");

		*((uint16 *)&half + 0) = (uint16)Framework::rand();
		*((uint16 *)&half + 1) = (uint16)Framework::rand();
	}

	result = (uint64)half << 32;

	if(Framework::rand_s(&half))
	{
		error_errno();

		error("random_residue() - error in Framework::rand_s()");

		*((uint16 *)&half + 0) = (uint16)Framework::rand();
		*((uint16 *)&half + 1) = (uint16)Framework::rand();
	}

	result |= (uint64)half;

	return result;
}




#if defined(_M_AMD64)

	/* Реализация в отдельном ассемблерном модуле */

#elif defined(_M_IX86)

extern "C"
__declspec(naked)
uint64
random_residue_wrapped()
{
	__asm
	{
		// save ebp and esp
		push ebp
		mov ebp, esp

		// align esp to 16 bytes boundary
		and esp, not 15

		// edx:eax = random_residue();
		call random_residue

		// restore ebp and esp
		mov esp, ebp
		pop ebp

		ret
	}
}




extern "C"
__declspec(naked)
uint64
random()
{
	__asm
	{

	//********** RDRAND ********************************************************************

		// if(!cpuid_rdrand) jump to residue
		mov al, byte ptr cpuid_rdrand
		test al, al
		jz residue

	//********** EAX ***********************************************************************

			// eax = rdrand()
			rdrand eax

			// if(CF == 1) jump to rdrand_edx - value is OK
			jc rdrand_edx

			// if(CF == 0) - value is not returned because of one of three reasons:
			// 1) failures in the random number generator circuitry;
			// 2) statistically anomalous data occurring by chance;
			// 3) exceeding the rate of the random number generator under heavy load.
			// In these cases we do limited number of repeats

			// count_register = 10
			mov ecx, 10

	rdrand_eax_cycle:

			// eax = rdrand()
			rdrand eax

			// if(CF == 1) jump to rdrand_edx - value is OK
			jc rdrand_edx

			// jump to rdrand_eax_cycle while(--ecx)
			loop rdrand_eax_cycle

		// Cycle was unsuccessful - jump to residue
		jmp residue

	//********** EDX ***********************************************************************

	rdrand_edx:

		// edx = rdrand()
		rdrand edx

		// if(CF == 1) jump to exit - both values are OK
		jc exit

			// count_register = 10
			mov ecx, 10

	rdrand_edx_cycle:

			// edx = rdrand()
			rdrand edx

			// if(CF == 1) jump to exit - both values are OK
			jc exit

			// jump to rdrand_edx_cycle while(--ecx)
			loop rdrand_edx_cycle

		// Cycle was unsuccessful - continue with residue

	//********** RESIDUE *******************************************************************

	residue:

		// edx:eax = random_residue();
		call random_residue_wrapped

	exit:

		ret

	}
}

#endif
