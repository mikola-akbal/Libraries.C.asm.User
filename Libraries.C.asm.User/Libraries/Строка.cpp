namespace
Фреймворк
{
	#ifndef String_H

		#define String_H

		#include <string.h>

	#endif
}




#include "Строка.h"
#include "Память.h"




#if defined(_M_AMD64)

	/* Реализация в отдельном ассемблерном модуле */

	extern "C"
	byte *
	Memory_Search
	(
		readonly byte * readonly Область_Поиска,
		readonly uint Длина_Области_Поиска,
		readonly byte * readonly Искомое,
		readonly uint Длина_Искомого
	);

#else

	extern "C"
	byte *
	Memory_Search
	(
		readonly byte * readonly Область_Поиска,
		readonly uint Длина_Области_Поиска,
		readonly byte * readonly Искомое,
		readonly uint Длина_Искомого
	)
	{
		// Если длина искомого равна 0,
		// считаем, что найдено в начале области поиска

		if (Длина_Искомого == 0)
		{
			return
			(byte *)Область_Поиска;
		}




		if (Длина_Области_Поиска < Длина_Искомого)
		{
			return
			null;
		}




		readonly
		byte *
		readonly
		Последний_Указатель =
		Область_Поиска + Длина_Области_Поиска - Длина_Искомого;




		readonly
		uint
		Количество_Сегментов =
		Длина_Искомого / length(uint);




		readonly
		uint
		Остаток =
		Длина_Искомого % length(uint);




		readonly
		byte *
		Текущий_Указатель =
		Область_Поиска;




		for (; Текущий_Указатель <= Последний_Указатель; Текущий_Указатель++)
		{
			bool Продолжить = false;

			for (uint Индекс = 0; Индекс < Количество_Сегментов; Индекс++)
			{
				if (*((uint *)Текущий_Указатель + Индекс) != *((uint *)Искомое + Индекс))
				{
					Продолжить = true;

					break;
				}
			}

			if (Продолжить)
			{
				continue;
			}




			for (uint Индекс = 0; Индекс < Остаток; Индекс++)
			{
				if(*(Текущий_Указатель + Количество_Сегментов * length(uint) + Индекс) != *(Искомое + Количество_Сегментов * length(uint) + Индекс))
				{
					Продолжить = true;

					break;
				}
			}

			if (Продолжить)
			{
				continue;
			}




			return
			(byte *)Текущий_Указатель;
		}




		return
		null;
	}

#endif




namespace
Память
{
	proc
	Обнулить
	(
		generic * readonly Назначение,
		readonly uint Длина
	)
	{
		if (Назначение == null)
		{
			Строка::Исключение Исключение;

			Исключение.Сообщение = L"Назначение == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		// Если Длина нулевая - заполнять нечего

		if (Длина == 0)
		{
			return;
		}




		Фреймворк::memset
		(
			Назначение,		// void * dest
			0,				// int c
			Длина			// size_t count
		);
	}




	proc
	Копировать
	(
		generic * readonly Назначение,
		readonly generic * readonly Источник,
		readonly uint Длина
	)
	{
		if (Назначение == null)
		{
			Строка::Исключение Исключение;

			Исключение.Сообщение = L"Назначение == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}

		if (Источник == null)
		{
			Строка::Исключение Исключение;

			Исключение.Сообщение = L"Источник == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		// Если Длина нулевая - копировать нечего

		if (Длина == 0)
		{
			return;
		}




		Фреймворк::memcpy
		(
			Назначение,		// void * dest
			Источник,		// const void * src
			Длина			// size_t count
		);
	}




	bool
	Одинаковая
	(
		readonly generic * readonly Память_0,
		readonly generic * readonly Память_1,
		readonly uint Длина
	)
	{
		if (Память_0 == null)
		{
			Строка::Исключение Исключение;

			Исключение.Сообщение = L"Память_0 == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}

		if (Память_1 == null)
		{
			Строка::Исключение Исключение;

			Исключение.Сообщение = L"Память_1 == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		// Если две области памяти имеет нулевую длину,
		// считаем, что они одинаковые

		if (Длина == 0)
		{
			return
			true;
		}




		readonly
		int
		Результат =
		Фреймворк::memcmp
		(
			Память_0,		// const void *buffer1
			Память_1,		// const void *buffer2
			Длина			// size_t count
		);




		if (Результат == 0)
		{
			return
			true;
		}
		else
		{
			return
			false;
		}
	}




	bool
	Различается
	(
		readonly generic * readonly Память_0,
		readonly generic * readonly Память_1,
		readonly uint Длина
	)
	{
		return
		not
		Одинаковая
		(
			Память_0,		// readonly generic * readonly Память_0
			Память_1,		// readonly generic * readonly Память_1
			Длина			// readonly uint Длина
		);
	}




	byte *
	Найти
	(
		readonly byte * readonly Область_Поиска,
		readonly uint Длина_Области_Поиска,
		readonly byte * readonly Искомое,
		readonly uint Длина_Искомого
	)
	{
		if (Область_Поиска == null)
		{
			Строка::Исключение Исключение;

			Исключение.Сообщение = L"Область_Поиска == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}

		if (Искомое == null)
		{
			Строка::Исключение Исключение;

			Исключение.Сообщение = L"Искомое == null";

			Исключение.Файл = __FILEW__;

			Исключение.Номер_Строки = __LINE__;

			throw Исключение;
		}




		return
		Memory_Search
		(
			Область_Поиска,				// readonly byte * readonly Область_Поиска
			Длина_Области_Поиска,		// readonly uint Длина_Области_Поиска
			Искомое,					// readonly byte * readonly Искомое
			Длина_Искомого				// readonly uint Длина_Искомого
		);
	}
}
