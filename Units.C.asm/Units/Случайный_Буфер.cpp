namespace Framework
{
	#ifndef Stdlib_H

		#define Stdlib_H

		/* rand_s depends on the RtlGenRandom API, which is only available in Windows XP and later. */
		#define _CRT_RAND_S

		#include <stdlib.h>

	#endif
}




#include "Generic.h"

#include "Память.h"
#include "errors.h"
#include "time.h"




static
proc
Seed_Rand()
{
	unsigned int Seed_Value;




	nano_seconds Nano_Seconds;

	if (nanoseconds_since_unix_epoch(&Nano_Seconds) == true)
	{
		Seed_Value = Nano_Seconds.nanoseconds;
	}
	else
	{
		Seed_Value = 0xAE248522;
	}




	Framework::srand(Seed_Value);
}




static
uint64
Rand_S()
{
	uint64 Результат;

	uint32 Половина;




	if (Framework::rand_s(&Половина))
	{
		error_errno();

		error("Rand_S() - error in Framework::rand_s()");

		*((uint16 *)&Половина + 0) = (uint16)Framework::rand();

		*((uint16 *)&Половина + 1) = (uint16)Framework::rand();
	}

	Результат = (uint64)Половина << 32;




	if (Framework::rand_s(&Половина))
	{
		error_errno();

		error("Rand_S() - error in Framework::rand_s()");

		*((uint16 *)&Половина + 0) = (uint16)Framework::rand();

		*((uint16 *)&Половина + 1) = (uint16)Framework::rand();
	}

	Результат |= (uint64)Половина;




	return Результат;
}




byte *
Выделить_Буфер_Определённой_Длины_И_Заполнить_Его_Случайными_Значениями(readonly uint Длина_Буфера)
{
	if (Длина_Буфера == 0)
	{
		error(L"Выделить_Буфер_Определённой_Длины_И_Заполнить_Его_Случайными_Значениями() - Length == 0");

		return null;
	}




	byte *
	Буфер =
	(byte *)
	Память::Выделить(Длина_Буфера);




	Seed_Rand();




	byte * Текущий_Указатель = Буфер;




	while (true)
	{
		if (Текущий_Указатель >= Буфер + Длина_Буфера)
		{
			break;
		}




		uint64 Случайное_Значение = Rand_S();




		uint Остаток = Буфер + Длина_Буфера - Текущий_Указатель;

		// Whole uint64
		if (length(uint64) <= Остаток)
		{
			*(uint64 *)Текущий_Указатель = Случайное_Значение;

			Текущий_Указатель += length(uint64);
		}
		// Less then uint64
		else
		{
			for (uint Индекс = 0; Индекс < Остаток; Индекс++)
			{
				byte Random_Byte = (byte)Случайное_Значение;

				*Текущий_Указатель = Random_Byte;

				Текущий_Указатель++;

				Случайное_Значение >>= 8;
			}
		}
	}




	return Буфер;
}




byte *
Выделить_Буфер_Случайной_Длины_И_Заполнить_Его_Случайными_Значениями(readonly uint Минимальная_Длина, readonly uint Максимальная_Длина)
{
	if (Минимальная_Длина == 0)
	{
		error(L"Выделить_Буфер_Случайной_Длины_И_Заполнить_Его_Случайными_Значениями() - Минимальная_Длина == 0");

		return null;
	}

	if (Минимальная_Длина > Максимальная_Длина)
	{
		error(L"Выделить_Буфер_Случайной_Длины_И_Заполнить_Его_Случайными_Значениями() - Минимальная_Длина > Максимальная_Длина");

		return null;
	}




	uint Difference = Максимальная_Длина - Минимальная_Длина + 1; // Difference > 0

	Seed_Rand();

	uint64 Случайное_Значение = Rand_S();

	uint Случайное_Смещение = Случайное_Значение % Difference;

	uint Случайная_Длина = Минимальная_Длина + Случайное_Смещение;




	return Выделить_Буфер_Определённой_Длины_И_Заполнить_Его_Случайными_Значениями(Случайная_Длина);
}
