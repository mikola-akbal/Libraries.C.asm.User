#pragma once




#include "Generic.h"
#include "Исключение.h"




/// <summary>
/// Реестр
/// </summary>
namespace
Реестр
{
	/// <summary>
	/// Исключение реестра
	/// </summary>
	class
	Исключение_Реестра : public Исключение
	{
		public:
		Исключение_Реестра() : Исключение()
		{
			Имя_Типа = L"Исключение_Реестра";
		}
	};




	/// <summary>
	/// Исключение, выбрасываемое в случае, если не найден ключ или значение
	/// </summary>
	class
	Не_Найдено : public Исключение_Реестра
	{
		public:
		Не_Найдено() : Исключение_Реестра()
		{
			Имя_Типа = L"Реестр::Не_Найдено";
		}
	};




	/// <summary>
	/// Исключение, выбрасываемое в случае, если ключ не найден
	/// </summary>
	class
	Ключ_Не_Найден : public Не_Найдено
	{
		public:
		Ключ_Не_Найден() : Не_Найдено()
		{
			Имя_Типа = L"Реестр::Ключ_Не_Найден";
		}
	};




	/// <summary>
	/// Исключение, выбрасываемое в случае, если значение не найдено
	/// </summary>
	class
	Значение_Не_Найдено : public Не_Найдено
	{
		public:
		Значение_Не_Найдено() : Не_Найдено()
		{
			Имя_Типа = L"Реестр::Значение_Не_Найдено";
		}
	};




	/// <summary>
	/// Исключение, выбрасываемое в случае несоответствия типа данных значения
	/// </summary>
	class
	Несоответствие_Типа_Данных : public Исключение_Реестра
	{
		public:
		Несоответствие_Типа_Данных() : Исключение_Реестра()
		{
			Имя_Типа = L"Реестр::Несоответствие_Типа_Данных";
		}
	};




	/// <summary>
	/// Корень реестра
	/// </summary>
	namespace Корень
	{
		/// <summary>
		/// Корень реестра ClassesRoot
		/// </summary>
		readonly
		uint8
		ClassesRoot = 0;




		/// <summary>
		/// Корень реестра CurrentUser
		/// </summary>
		readonly
		uint8
		CurrentUser = 1;




		/// <summary>
		/// Корень реестра LocalMachine
		/// </summary>
		readonly
		uint8
		LocalMachine = 2;




		/// <summary>
		/// Корень реестра Users
		/// </summary>
		readonly
		uint8
		Users = 3;




		/// <summary>
		/// Корень реестра CurrentConfig
		/// </summary>
		readonly
		uint8
		CurrentConfig = 5;
	}




	uint32
	Прочитать_Uint32
	(
		readonly uint8 Корень,
		readonly uni_16_le * readonly Путь_Ключа,
		readonly uni_16_le * readonly Имя_Значения
	);




	proc
	Записать_Uint32
	(
		readonly uint8 Корень,
		readonly uni_16_le * readonly Путь_Ключа,
		readonly uni_16_le * readonly Имя_Значения,
		readonly uint32 Значение
	);
}
