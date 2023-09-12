namespace
Фреймворк
{
	#ifndef String_H

		#define String_H

		#include <string.h>

	#endif




	#ifndef Stdlib_H

		#define Stdlib_H

		#include <stdlib.h>

	#endif
}




#include "Строка.h"
#include "Память.h"
#include "Файл.h"




namespace
Строка
{
	namespace
	Uni_16_Le
	{
		bool
		Различаются
		(
			readonly uni_16_le * readonly Строка_0,
			readonly uni_16_le * readonly Строка_1
		)
		{
			return
			not
			Одинаковые(Строка_0, Строка_1);
		}




		readonly
		uni_16_le *
		Найти_Первое_Вхождение
		(
			readonly uni_16_le * readonly Строка,
			readonly uni_16_le * readonly Подстрока
		)
		{
			if (Строка == null)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Строка == null";

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}

			if (Подстрока == null)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Подстрока == null";

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			readonly
			uni_16_le *
			Первое_Вхождение =
			Фреймворк::wcsstr
			(
				Строка,			// const wchar_t * str
				Подстрока		// const wchar_t * strSearch
			);




			return
			Первое_Вхождение;
		}




		uni_16_le *
		Найти_Первое_Вхождение
		(
			uni_16_le * readonly Строка,
			readonly uni_16_le * readonly Подстрока
		)
		{
			if (Строка == null)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Строка == null";

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}

			if (Подстрока == null)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Подстрока == null";

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			uni_16_le *
			readonly
			Первое_Вхождение =
			Фреймворк::wcsstr
			(
				Строка,			// wchar_t * str
				Подстрока		// const wchar_t * strSearch
			);




			return
			Первое_Вхождение;
		}
	}




	namespace
	Ascii_8
	{
		uint
		Длина_В_Байтах(readonly ascii8 * readonly Строка_Ascii_8)
		{
			return
			Фреймворк::strlen(Строка_Ascii_8);
		}




		bool
		Одинаковые
		(
			readonly ascii8 * readonly Строка_0,
			readonly ascii8 * readonly Строка_1
		)
		{
			if (Строка_0 == null)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Строка_0 == null";

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}

			if (Строка_1 == null)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Строка_1 == null";

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			int
			Результат =
			Фреймворк::strcmp
			(
				Строка_0,		// const char * string1
				Строка_1		// const char * string2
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
		Различаются
		(
			readonly ascii8 * readonly Строка_0,
			readonly ascii8 * readonly Строка_1
		)
		{
			return
			not
			Одинаковые(Строка_0, Строка_1);
		}




		readonly
		ascii8 *
		Найти_Первое_Вхождение
		(
			readonly ascii8 * readonly Строка,
			readonly ascii8 * readonly Подстрока
		)
		{
			if (Строка == null)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Строка == null";

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}

			if (Подстрока == null)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Подстрока == null";

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			readonly
			ascii8 *
			Первое_Вхождение =
			Фреймворк::strstr
			(
				Строка,			// const char * str
				Подстрока		// const char * strSearch
			);




			return
			Первое_Вхождение;
		}




		ascii8 *
		Найти_Первое_Вхождение
		(
			ascii8 * readonly Строка,
			readonly ascii8 * readonly Подстрока
		)
		{
			if (Строка == null)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Строка == null";

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}

			if (Подстрока == null)
			{
				Строка::Исключение Исключение;

				Исключение.Сообщение = L"Подстрока == null";

				Исключение.Файл = __FILEW__;

				Исключение.Номер_Строки = __LINE__;

				throw Исключение;
			}




			ascii8 *
			Первое_Вхождение =
			Фреймворк::strstr
			(
				Строка,			// char * str
				Подстрока		// const char * strSearch
			);




			return
			Первое_Вхождение;
		}
	}
}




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
