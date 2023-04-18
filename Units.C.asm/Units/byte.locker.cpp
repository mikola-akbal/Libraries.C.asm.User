#include ".\Generic.h"

#include ".\byte.locker.h"




proc
byte_locker_initialize(byte * byte)
{
	*byte = byte_locker_marker_free;
}




#if defined(_M_AMD64)

	/* Реализация в отдельном ассемблерном модуле */

#elif defined(_M_IX86)

extern "C"
__declspec(naked)
proc
byte_lock(byte * byte)
{
	__asm
	{
		// al = маркер занятого локера
		mov al, 1

		// ecx = адрес локера
		mov ecx, dword ptr[esp + 4]

	exchange_cycle:

		// Атомарный обмен : byte <=> al(сигнал LOCK# генерируется для этой инструкции автоматически)
		xchg byte ptr[ecx], al

		// Если локер всё ещё занят другим потоком - повторить
		test al, al
		jnz exchange_cycle

		// Готово - локер занят этим потоком

		ret
	}
}




extern "C"
__declspec(naked)
proc
byte_unlock(byte * byte)
{
	__asm
	{
		// ecx = адрес локера
		mov ecx, dword ptr[esp + 4]

		// *byte = 0
		mov byte ptr[ecx], 0

		ret
	}
}

#endif
