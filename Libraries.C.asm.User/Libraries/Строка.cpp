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
}
