#pragma once




#include ".\Generic.h"




/// <summary>
/// Атомарный инкремент.
/// 
/// Возвращает начальное значение переменной.
/// </summary>
extern "C" uint32 atomic_32_increment(uint32 * variable);
