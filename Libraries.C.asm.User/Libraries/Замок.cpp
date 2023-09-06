namespace
Фреймворк
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif




	#ifndef Emmintrin_H

		#define Emmintrin_H

		#include <emmintrin.h>

	#endif
}




#include "Generic.h"
#include "Interlocked.h"
#include "Замок.h"




namespace
Замок
{
	/// <summary>
	/// Значение свободного Замка
	/// </summary>
	readonly
	byte
	Свободен =
	0;




	/// <summary>
	/// Значение занятого Замка
	/// </summary>
	readonly
	byte
	Занят =
	1;




	proc
	Занять(byte * readonly Замок)
	{
		if (Замок == null)
		{
			Исключение_Замка Исключение_Замка;

			Исключение_Замка.Сообщение = L"Замок == null";

			Исключение_Замка.Файл = __FILEW__;

			Исключение_Замка.Номер_Строки = __LINE__;

			throw Исключение_Замка;
		}




		// Цикл занятия

		while (true)
		{
			readonly
			byte
			Предыдущее_Значение =
			Interlocked::Обмен
			(
				(uint8 volatile *)Замок,		// uint8 volatile * readonly Переменная
				(uint8)Занят					// readonly uint8 Обмен
			);




			// Если предыдущее значение равно Свободен,
			// Замок оказался занят этим потоком в результате последней операции обмена

			if (Предыдущее_Значение == Свободен)
			{
				return;
			}




			Фреймворк::_mm_pause();
		}
	}




	proc
	Освободить(byte * readonly Замок)
	{
		if (Замок == null)
		{
			Исключение_Замка Исключение_Замка;

			Исключение_Замка.Сообщение = L"Замок == null";

			Исключение_Замка.Файл = __FILEW__;

			Исключение_Замка.Номер_Строки = __LINE__;

			throw Исключение_Замка;
		}




		*Замок = Замок::Свободен;
	}
}
