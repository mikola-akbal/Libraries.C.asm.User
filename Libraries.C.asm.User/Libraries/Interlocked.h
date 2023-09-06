#pragma once




#include "Generic.h"




/// <summary>
/// Interlocked
/// </summary>
namespace
Interlocked
{
	/// <summary>
	/// Interlocked-инкремент переменной int32
	/// </summary>
	/// 
	/// <returns>
	/// Результат инкремента
	/// </returns>
	int32
	Инкремент(int32 * readonly Переменная);




	/// <summary>
	/// Interlocked-инкремент переменной uint32
	/// </summary>
	/// 
	/// <returns>
	/// Результат инкремента
	/// </returns>
	uint32
	Инкремент(uint32 * readonly Переменная);




	/// <summary>
	/// Interlocked-инкремент переменной int64
	/// </summary>
	/// 
	/// <returns>
	/// Результат инкремента
	/// </returns>
	int64
	Инкремент(int64 * readonly Переменная);




	/// <summary>
	/// Interlocked-инкремент переменной uint64
	/// </summary>
	/// 
	/// <returns>
	/// Результат инкремента
	/// </returns>
	uint64
	Инкремент(uint64 * readonly Переменная);




	/// <summary>
	/// Interlocked-декремент переменной int32
	/// </summary>
	/// 
	/// <returns>
	/// Результат декремента
	/// </returns>
	int32
	Декремент(int32 * readonly Переменная);




	/// <summary>
	/// Interlocked-декремент переменной uint32
	/// </summary>
	/// 
	/// <returns>
	/// Результат декремента
	/// </returns>
	uint32
	Декремент(uint32 * readonly Переменная);




	/// <summary>
	/// Interlocked-декремент переменной int64
	/// </summary>
	/// 
	/// <returns>
	/// Результат декремента
	/// </returns>
	int64
	Декремент(int64 * readonly Переменная);




	/// <summary>
	/// Interlocked-декремент переменной uint64
	/// </summary>
	/// 
	/// <returns>
	/// Результат декремента
	/// </returns>
	uint64
	Декремент(uint64 * readonly Переменная);




	/// <summary>
	/// Interlocked-добавление к переменной int32
	/// </summary>
	/// 
	/// <returns>
	/// Результат добавления
	/// </returns>
	int32
	Добавить
	(
		int32 * readonly Переменная,
		readonly int32 Добавить
	);




	/// <summary>
	/// Interlocked-добавление к переменной uint32
	/// </summary>
	/// 
	/// <returns>
	/// Результат добавления
	/// </returns>
	uint32
	Добавить
	(
		uint32 * readonly Переменная,
		readonly uint32 Добавить
	);




	/// <summary>
	/// Interlocked-добавление к переменной int64
	/// </summary>
	/// 
	/// <returns>
	/// Результат добавления
	/// </returns>
	int64
	Добавить
	(
		int64 * readonly Переменная,
		readonly int64 Добавить
	);




	/// <summary>
	/// Interlocked-добавление к переменной uint64
	/// </summary>
	/// 
	/// <returns>
	/// Результат добавления
	/// </returns>
	uint64
	Добавить
	(
		uint64 * readonly Переменная,
		readonly uint64 Добавить
	);
}
