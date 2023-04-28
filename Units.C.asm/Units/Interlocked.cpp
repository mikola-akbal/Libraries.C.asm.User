namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Generic.h"




namespace Interlocked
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




	int32
	Инкремент(int32 * readonly Переменная)
	{
		readonly
		Framework::LONG
		Результат =
		Framework::_InlineInterlockedAdd
		(
			(Framework::LONG *)Переменная,		// [in, out] LONG volatile * Addend
			1									// [in]      LONG            Value
		);




		return Результат;
	}




	int64
	Инкремент(int64 * readonly Переменная)
	{
		readonly
		Framework::LONG64
		Результат =
		Framework::_InlineInterlockedAdd64
		(
			(Framework::LONG64 *)Переменная,		// [in, out] LONG64 volatile *Addend
			1										// [in]      LONG64          Value
		);




		return Результат;
	}




	int32
	Декремент(int32 * readonly Переменная)
	{
		readonly
		Framework::LONG
		Результат =
		Framework::_InlineInterlockedAdd
		(
			(Framework::LONG *)Переменная,		// [in, out] LONG volatile * Addend
			(-1)								// [in]      LONG            Value
		);




		return Результат;
	}




	int64
	Декремент(int64 * readonly Переменная)
	{
		readonly
		Framework::LONG64
		Результат =
		Framework::_InlineInterlockedAdd64
		(
			(Framework::LONG64 *)Переменная,		// [in, out] LONG64 volatile *Addend
			(-1)									// [in]      LONG64          Value
		);




		return Результат;
	}




	int32
	Добавить
	(
		int32 * readonly Переменная,
		readonly int32 Добавить
	)
	{
		readonly
		Framework::LONG
		Результат =
		Framework::_InlineInterlockedAdd
		(
			(Framework::LONG *)Переменная,		// [in, out] LONG volatile * Addend,
			Добавить							// [in] LONG Value
		);




		return Результат;
	}




	int64
	Добавить
	(
		int64 * readonly Переменная,
		readonly int64 Добавить
	)
	{
		readonly
		Framework::LONG64
		Результат =
		Framework::_InlineInterlockedAdd64
		(
			(Framework::LONG64 *)Переменная,		// [in, out] LONG64 volatile *Addend
			Добавить								// [in]      LONG64          Value
		);




		return Результат;
	}
}
