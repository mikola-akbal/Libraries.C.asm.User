namespace
Фреймворк
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Generic.h"




namespace
Interlocked
{
	// LONG
	// 
	// A 32-bit signed integer. The range is -2147483648 through 2147483647 decimal.
	// 
	// This type is declared in WinNT.h as follows:
	// 
	// typedef long LONG;




	// A LONG64 is a 64-bit signed integer.
	// 
	// This type is declared as follows :
	// 
	// typedef signed __int64 LONG64, * PLONG64;




	// Двоичная арифметика выполняется одинаково:
	// 
	// 1) и для знаковых значений со старшим битом, обозначающим знак;
	// 2) и для беззнаковых значений со старшим битом в обычной роли значащего бита.
	// 
	// В ассемблере есть только одна инструкция - и для сложения и для вычитания.




	int32
	Инкремент(int32 * readonly Переменная)
	{
		readonly
		Фреймворк::LONG
		Результат =
		Фреймворк::_InlineInterlockedAdd
		(
			(Фреймворк::LONG *)Переменная,		// [in, out] LONG volatile * Addend
			1									// [in]      LONG            Value
		);




		return
		Результат;
	}




	uint32
	Инкремент(uint32 * readonly Переменная)
	{
		readonly
		Фреймворк::LONG
		Результат =
		Фреймворк::_InlineInterlockedAdd
		(
			(Фреймворк::LONG *)Переменная,		// [in, out] LONG volatile * Addend
			1									// [in]      LONG            Value
		);




		return
		(uint32)Результат;
	}




	int64
	Инкремент(int64 * readonly Переменная)
	{
		readonly
		Фреймворк::LONG64
		Результат =
		Фреймворк::_InlineInterlockedAdd64
		(
			(Фреймворк::LONG64 *)Переменная,		// [in, out] LONG64 volatile *Addend
			1										// [in]      LONG64          Value
		);




		return
		Результат;
	}




	uint64
	Инкремент(uint64 * readonly Переменная)
	{
		readonly
		Фреймворк::LONG64
		Результат =
		Фреймворк::_InlineInterlockedAdd64
		(
			(Фреймворк::LONG64 *)Переменная,		// [in, out] LONG64 volatile *Addend
			1										// [in]      LONG64          Value
		);




		return
		(uint64)Результат;
	}




	int32
	Декремент(int32 * readonly Переменная)
	{
		readonly
		Фреймворк::LONG
		Результат =
		Фреймворк::_InlineInterlockedAdd
		(
			(Фреймворк::LONG *)Переменная,		// [in, out] LONG volatile * Addend
			(-1)								// [in]      LONG            Value
		);




		return
		Результат;
	}




	uint32
	Декремент(uint32 * readonly Переменная)
	{
		readonly
		Фреймворк::LONG
		Результат =
		Фреймворк::_InlineInterlockedAdd
		(
			(Фреймворк::LONG *)Переменная,		// [in, out] LONG volatile * Addend
			(-1)								// [in]      LONG            Value
		);




		return
		(uint32)Результат;
	}




	int64
	Декремент(int64 * readonly Переменная)
	{
		readonly
		Фреймворк::LONG64
		Результат =
		Фреймворк::_InlineInterlockedAdd64
		(
			(Фреймворк::LONG64 *)Переменная,		// [in, out] LONG64 volatile *Addend
			(-1)									// [in]      LONG64          Value
		);




		return
		Результат;
	}




	uint64
	Декремент(uint64 * readonly Переменная)
	{
		readonly
		Фреймворк::LONG64
		Результат =
		Фреймворк::_InlineInterlockedAdd64
		(
			(Фреймворк::LONG64 *)Переменная,		// [in, out] LONG64 volatile *Addend
			(-1)									// [in]      LONG64          Value
		);




		return
		(uint64)Результат;
	}




	int32
	Добавить
	(
		int32 * readonly Переменная,
		readonly int32 Добавить
	)
	{
		readonly
		Фреймворк::LONG
		Результат =
		Фреймворк::_InlineInterlockedAdd
		(
			(Фреймворк::LONG *)Переменная,		// [in, out] LONG volatile * Addend,
			(Фреймворк::LONG)  Добавить			// [in] LONG Value
		);




		return
		Результат;
	}




	uint32
	Добавить
	(
		uint32 * readonly Переменная,
		readonly uint32 Добавить
	)
	{
		readonly
		Фреймворк::LONG
		Результат =
		Фреймворк::_InlineInterlockedAdd
		(
			(Фреймворк::LONG *)Переменная,		// [in, out] LONG volatile * Addend,
			(Фреймворк::LONG)  Добавить			// [in] LONG Value
		);




		return
		(uint32)Результат;
	}




	int64
	Добавить
	(
		int64 * readonly Переменная,
		readonly int64 Добавить
	)
	{
		readonly
		Фреймворк::LONG64
		Результат =
		Фреймворк::_InlineInterlockedAdd64
		(
			(Фреймворк::LONG64 *)Переменная,		// [in, out] LONG64 volatile *Addend
			(Фреймворк::LONG64)  Добавить			// [in]      LONG64          Value
		);




		return
		Результат;
	}




	uint64
	Добавить
	(
		uint64 * readonly Переменная,
		readonly uint64 Добавить
	)
	{
		readonly
		Фреймворк::LONG64
		Результат =
		Фреймворк::_InlineInterlockedAdd64
		(
			(Фреймворк::LONG64 *)Переменная,		// [in, out] LONG64 volatile *Addend
			(Фреймворк::LONG64)  Добавить			// [in]      LONG64          Value
		);




		return
		(uint64)Результат;
	}
}
