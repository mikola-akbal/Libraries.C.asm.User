#pragma once




#include "Generic.h"
#include "Исключение.h"




/// <summary>
/// Время
/// </summary>
namespace Время
{
	/// <summary>
	/// Исключение времени
	/// </summary>
	class Исключение_Времени : public Исключение
	{
		public: Исключение_Времени() : Исключение()
		{
			Имя_Типа = L"Исключение_Времени";
		}
	};




	/// <summary>
	/// Поля времени
	/// </summary>
	class
	Поля_Времени
	{
		/// <summary>
		/// Год.
		/// 
		/// 1601 ... 30827.
		/// </summary>
		public: uint16 Год;




		/// <summary>
		/// Месяц.
		/// 
		/// 1 ... 12.
		/// </summary>
		public: uint8 Месяц;




		/// <summary>
		/// День недели.
		/// 
		/// 1 (понедельник) ... 7 (воскресенье).
		/// </summary>
		public: uint8 День_Недели;




		/// <summary>
		/// День.
		/// 
		/// 1 ... 31.
		/// </summary>
		public: uint8 День;




		/// <summary>
		/// Час.
		/// 
		/// 0 ... 23.
		/// </summary>
		public: uint8 Час;




		/// <summary>
		/// Минута.
		/// 
		/// 0 ... 59.
		/// </summary>
		public: uint8 Минута;




		/// <summary>
		/// Секунда.
		/// 
		/// 0 ... 59.
		/// </summary>
		public: uint8 Секунда;




		/// <summary>
		/// Миллисекунда.
		/// 
		/// 0 ... 999.
		/// </summary>
		public: uint16 Миллисекунда;
	};




	/// <summary>
	/// Текущее время
	/// </summary>
	namespace Текущее
	{
		/// <summary>
		/// Заполняет Поля_Времени текущим временем UTC.
		/// 
		/// В случае ошибки выбрасывает Исключение_Времени.
		/// </summary>
		proc
		UTC(Поля_Времени * readonly Поля_Времени);




		/// <summary>
		/// Заполняет Поля_Времени текущим локальным временем.
		/// 
		/// В случае ошибки выбрасывает Исключение_Времени.
		/// </summary>
		proc
		Локальное(Поля_Времени * readonly Поля_Времени);




		/// <summary>
		/// Возвращает текущее время UTC в виде количества 100-наносекундных интервалов, прошедших с 1 января 1601 года.
		/// 
		/// В случае ошибки выбрасывает Исключение_Времени.
		/// </summary>
		uint64
		UTC_В_Виде_Количества_100_Наносекундных_Интервалов_С_1_Января_1601();




		/// <summary>
		/// Возвращает текущее время UTC в виде количества микросекунд, прошедших с 1 января 1601 года.
		/// 
		/// В случае ошибки выбрасывает Исключение_Времени.
		/// </summary>
		uint64
		UTC_В_Виде_Количества_Микросекунд_С_1_Января_1601();




		/// <summary>
		/// Возвращает текущее время UTC в виде количества миллисекунд, прошедших с 1 января 1601 года.
		/// 
		/// В случае ошибки выбрасывает Исключение_Времени.
		/// </summary>
		uint64
		UTC_В_Виде_Количества_Миллисекунд_С_1_Января_1601();




		/// <summary>
		/// Возвращает текущее время UTC в виде количества секунд, прошедших с 1 января 1601 года.
		/// 
		/// В случае ошибки выбрасывает Исключение_Времени.
		/// </summary>
		uint64
		UTC_В_Виде_Количества_Секунд_С_1_Января_1601();
	}




	/// <summary>
	/// Время Unix
	/// </summary>
	namespace Unix
	{
		typedef struct
		{
			/* Generally 0-59, can be 60-61 for leap seconds */
			uint8 second;

			/* 0-59 */
			uint8 minute;

			/* 0-23 */
			uint8 hour;

			/* 1-31 */
			uint8 day;

			/* 1-12 */
			uint8 month;

			/* 1970-3000 */
			uint32 year;
		} Поля_Времени_Unix;




		class Наносекунды
		{
			public: uint64 Секунды;

			public: uint32 Наносекунды;
		};




		class Миллисекунды
		{
			public: uint64 Секунды;

			public: uint32 Миллисекунды;
		};




		/// <summary>
		/// Gives seconds since Unix Epoch (UTC 00:00:00 01.01.1970)
		/// </summary>
		uint64 Секунды_Utc_С_Начала_Эпохи_Unix();



		/// <summary>
		/// Gives milliseconds since Unix Epoch (UTC 00:00:00 01.01.1970)
		/// </summary>
		proc Миллисекунды_Utc_С_Начала_Эпохи_Unix(Миллисекунды * readonly Миллисекунды);




		/// <summary>
		/// Gives milliseconds since Unix Epoch (UTC 00:00:00 01.01.1970)
		/// </summary>
		uint64 Миллисекунды_Utc_С_Начала_Эпохи_Unix();




		/// <summary>
		/// Gives nanoseconds since Unix Epoch (UTC 00:00:00 01.01.1970)
		/// </summary>
		proc Наносекунды_Utc_С_Начала_Эпохи_Unix(Наносекунды * readonly Наносекунды);




		/// <summary>
		/// Converts seconds since Unix Epoch to local time fields
		/// </summary>
		proc seconds_to_local_time(readonly uint64 Секунды, Поля_Времени_Unix * readonly Поля);




		/// <summary>
		/// Converts seconds since Unix Epoch to Greenwich Mean Time fields
		/// </summary>
		proc seconds_to_greenwich_time(readonly uint64 Секунды, Поля_Времени_Unix * readonly Поля);
	}
}
