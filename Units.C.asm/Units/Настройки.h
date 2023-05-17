#pragma once




#include "Generic.h"
#include "Исключение.h"




/// <summary>
/// Настройки
/// </summary>
namespace Настройки
{
	/// <summary>
	/// Исключение настроек
	/// </summary>
	class Исключение_Настроек : public Исключение
	{
		public: Исключение_Настроек() : Исключение()
		{
			Имя_Типа = L"Исключение_Настроек";
		}
	};
}
