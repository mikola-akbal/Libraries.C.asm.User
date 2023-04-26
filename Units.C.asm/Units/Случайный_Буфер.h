#pragma once




#include "Generic.h"




/// <summary>
/// Allocates Buffer of certain length and fills it with random values.
/// 
/// Random values are not cryptographically strong.
/// This Buffer is for testing.
/// 
/// You must free the Buffer after using.
/// </summary>
/// 
/// <param name="Length">Length of Buffer in bytes</param>
/// 
/// <returns>Pointer on the Buffer or null in case of error</returns>
byte *
Выделить_Буфер_Определённой_Длины_И_Заполнить_Его_Случайными_Значениями(readonly uint Длина_Буфера);




/// <summary>
/// Allocates Buffer of random length and fills it with random values.
/// 
/// Random values are not cryptographically strong.
/// This Buffer is for testing.
/// 
/// You must free the Buffer after using.
/// </summary>
/// 
/// <param name="Минимальная_Длина">Minimal length of Buffer in bytes</param>
/// <param name="Максимальная_Длина">Maximal length of Buffer in bytes</param>
/// 
/// <returns>Pointer on the Buffer or null in case of error</returns>
byte *
Выделить_Буфер_Случайной_Длины_И_Заполнить_Его_Случайными_Значениями(readonly uint Минимальная_Длина, readonly uint Максимальная_Длина);
