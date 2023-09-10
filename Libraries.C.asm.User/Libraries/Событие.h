#pragma once




#include "Generic.h"
#include "Исключение.h"




/// <summary>
/// Событие
/// </summary>
namespace
Событие
{
	/// <summary>
	/// Исключение События
	/// </summary>
	class
	Исключение : public ::Исключение
	{
		public:
		Исключение() : ::Исключение()
		{
			Имя_Типа = L"Событие::Исключение";
		}
	};




	/// <summary>
	/// Описатель События
	/// </summary>
	/// 
	/// <remarks>
	/// WinNT.h:
	/// 
	/// typedef PVOID HANDLE;
	/// </remarks>
	typedef
	generic *
	Описатель;




	/// <summary>
	/// Создаёт событие Windows.
	/// 
	/// В случае ошибки выбрасывает Исключение События.
	/// </summary>
	/// 
	/// <returns>
	/// Описатель события, который гарантированно не равен null
	/// </returns>
	Событие::Описатель
	Создать();




	proc
	Закрыть(readonly Событие::Описатель Описатель);




	proc
	Установить(readonly Событие::Описатель Описатель);




	proc
	Сбросить(readonly Событие::Описатель Описатель);




	proc
	Пульс(readonly Событие::Описатель Описатель);




	#if !defined(Бесконечность)
		/* WinBase.h: #define INFINITE 0xFFFFFFFF */
		#define Бесконечность (0xFFFFFFFF)
	#endif




	/// <summary>
	/// Ожидание установки события.
	/// 
	/// В случае ошибки выбрасывает Исключение События.
	/// </summary>
	/// 
	/// <returns>
	/// true - событие установлено.
	/// false - таймаут.
	/// </returns>
	bool
	Ожидание_Установки
	(
		readonly Событие::Описатель Описатель,
		readonly uint32 Миллисекунды = Бесконечность
	);
}
