#include ".\Generic.h"

#include ".\atomic.h"




#if defined(_M_AMD64)

	/* Реализация в отдельном ассемблерном модуле */

#elif defined(_M_IX86)

extern "C"
__declspec(naked)
uint32
atomic_32_increment(uint32 * variable)
{
	__asm
	{
		// eax = значение инкремента
		mov eax, 1

		// ecx = variable
		mov ecx, dword ptr[esp + 4]

		// Atomic exchange and add:
		//  1) variable <=> eax - (*variable == 1), (eax = initial value of variable)
		//  2)* variable += eax - resulting value in variable is(initial + 1)
		lock xadd dword ptr [ecx], eax

		// Ready - eax contains initial value of variable

		ret
	}
}

#endif
