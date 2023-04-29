namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif




	#ifndef Time_H

		#define Time_H

		#define _CRT_SECURE_NO_WARNINGS

		#include <time.h>

	#endif
}




#include "Generic.h"
#include "Время.h"




namespace Время
{
	static
	proc
	System_Time_В_Поля_Времени
	(
		readonly Framework::SYSTEMTIME * readonly System_Time,
		Поля_Времени * readonly Поля_Времени
	)
	{
		if (System_Time == null)
		{
			Исключение_Времени Исключение_Времени;

			Исключение_Времени.Сообщение = L"System_Time == null";

			Исключение_Времени.Файл = __FILEW__;

			Исключение_Времени.Номер_Строки = __LINE__;

			throw Исключение_Времени;
		}

		if (Поля_Времени == null)
		{
			Исключение_Времени Исключение_Времени;

			Исключение_Времени.Сообщение = L"Поля_Времени == null";

			Исключение_Времени.Файл = __FILEW__;

			Исключение_Времени.Номер_Строки = __LINE__;

			throw Исключение_Времени;
		}




		// The year. The valid values for this member are 1601 through 30827.

		Поля_Времени->Год = System_Time->wYear;




		// The month. This member can be one of the following values.
		// 
		// 1 - January
		// 2 - February
		// 3 - March
		// 4 - April
		// 5 - May
		// 6 - June
		// 7 - July
		// 8 - August
		// 9 - September
		// 10 - October
		// 11 - November
		// 12 - December

		if (System_Time->wMonth < 1 ||
			System_Time->wMonth > 12)
		{
			Исключение_Времени Исключение_Времени;

			Исключение_Времени.Сообщение = L"System_Time: wMonth < 1 || wMonth > 12";

			Исключение_Времени.Параметры_Uint64[0] = System_Time->wMonth;

			Исключение_Времени.Файл = __FILEW__;

			Исключение_Времени.Номер_Строки = __LINE__;

			throw Исключение_Времени;
		}

		Поля_Времени->Месяц = (uint8)System_Time->wMonth;




		// The day of the week. This member can be one of the following values.
		// 
		// 0 - Sunday
		// 1 - Monday
		// 2 - Tuesday
		// 3 - Wednesday
		// 4 - Thursday
		// 5 - Friday
		// 6 - Saturday

		if (System_Time->wDayOfWeek > 6)
		{
			Исключение_Времени Исключение_Времени;

			Исключение_Времени.Сообщение = L"System_Time: wDayOfWeek > 6";

			Исключение_Времени.Параметры_Uint64[0] = System_Time->wDayOfWeek;

			Исключение_Времени.Файл = __FILEW__;

			Исключение_Времени.Номер_Строки = __LINE__;

			throw Исключение_Времени;
		}

		Поля_Времени->День_Недели = (uint8)System_Time->wDayOfWeek;

		if (Поля_Времени->День_Недели == 0)
		{
			Поля_Времени->День_Недели = 7;
		}




		// The day of the month. The valid values for this member are 1 through 31.

		if (System_Time->wDay < 1 ||
			System_Time->wDay > 31)
		{
			Исключение_Времени Исключение_Времени;

			Исключение_Времени.Сообщение = L"System_Time: wDay < 1 || wDay > 31";

			Исключение_Времени.Параметры_Uint64[0] = System_Time->wDay;

			Исключение_Времени.Файл = __FILEW__;

			Исключение_Времени.Номер_Строки = __LINE__;

			throw Исключение_Времени;
		}

		Поля_Времени->День = (uint8)System_Time->wDay;




		// The hour. The valid values for this member are 0 through 23.

		if (System_Time->wHour > 23)
		{
			Исключение_Времени Исключение_Времени;

			Исключение_Времени.Сообщение = L"System_Time: wHour > 23";

			Исключение_Времени.Параметры_Uint64[0] = System_Time->wHour;

			Исключение_Времени.Файл = __FILEW__;

			Исключение_Времени.Номер_Строки = __LINE__;

			throw Исключение_Времени;
		}

		Поля_Времени->Час = (uint8)System_Time->wHour;




		// The minute. The valid values for this member are 0 through 59.

		if (System_Time->wMinute > 59)
		{
			Исключение_Времени Исключение_Времени;

			Исключение_Времени.Сообщение = L"System_Time: wMinute > 59";

			Исключение_Времени.Параметры_Uint64[0] = System_Time->wMinute;

			Исключение_Времени.Файл = __FILEW__;

			Исключение_Времени.Номер_Строки = __LINE__;

			throw Исключение_Времени;
		}

		Поля_Времени->Минута = (uint8)System_Time->wMinute;




		// The second. The valid values for this member are 0 through 59.

		if (System_Time->wSecond > 59)
		{
			Исключение_Времени Исключение_Времени;

			Исключение_Времени.Сообщение = L"System_Time: wSecond > 59";

			Исключение_Времени.Параметры_Uint64[0] = System_Time->wSecond;

			Исключение_Времени.Файл = __FILEW__;

			Исключение_Времени.Номер_Строки = __LINE__;

			throw Исключение_Времени;
		}

		Поля_Времени->Секунда = (uint8)System_Time->wSecond;




		// The millisecond. The valid values for this member are 0 through 999.

		if (System_Time->wMilliseconds > 999)
		{
			Исключение_Времени Исключение_Времени;

			Исключение_Времени.Сообщение = L"System_Time: wMilliseconds > 999";

			Исключение_Времени.Параметры_Uint64[0] = System_Time->wMilliseconds;

			Исключение_Времени.Файл = __FILEW__;

			Исключение_Времени.Номер_Строки = __LINE__;

			throw Исключение_Времени;
		}

		Поля_Времени->Миллисекунда = System_Time->wMilliseconds;
	}




	static
	uint64
	File_Time_В_Количество_100_Наносекундных_Интервалов
	(
		readonly Framework::FILETIME * readonly File_Time
	)
	{
		if (File_Time == null)
		{
			Исключение_Времени Исключение_Времени;

			Исключение_Времени.Сообщение = L"File_Time == null";

			Исключение_Времени.Файл = __FILEW__;

			Исключение_Времени.Номер_Строки = __LINE__;

			throw Исключение_Времени;
		}




		Framework::ULARGE_INTEGER
		Large_Integer;




		Large_Integer.LowPart = File_Time->dwLowDateTime;

		Large_Integer.HighPart = File_Time->dwHighDateTime;




		return Large_Integer.QuadPart;
	}




	namespace Текущее
	{
		proc
		UTC(Поля_Времени * readonly Поля_Времени)
		{
			if (Поля_Времени == null)
			{
				Исключение_Времени Исключение_Времени;

				Исключение_Времени.Сообщение = L"Поля_Времени == null";

				Исключение_Времени.Файл = __FILEW__;

				Исключение_Времени.Номер_Строки = __LINE__;

				throw Исключение_Времени;
			}




			Framework::SYSTEMTIME
			System_Time;




			Framework::GetSystemTime
			(
				&System_Time		// [out] LPSYSTEMTIME lpSystemTime
			);




			System_Time_В_Поля_Времени
			(
				&System_Time,		// readonly Framework::SYSTEMTIME * readonly System_Time
				Поля_Времени		// Поля_Времени * readonly Поля_Времени
			);
		}




		proc
		Локальное(Поля_Времени * readonly Поля_Времени)
		{
			if (Поля_Времени == null)
			{
				Исключение_Времени Исключение_Времени;

				Исключение_Времени.Сообщение = L"Поля_Времени == null";

				Исключение_Времени.Файл = __FILEW__;

				Исключение_Времени.Номер_Строки = __LINE__;

				throw Исключение_Времени;
			}




			Framework::SYSTEMTIME
			System_Time;




			Framework::GetLocalTime
			(
				&System_Time		// [out] LPSYSTEMTIME lpSystemTime
			);




			System_Time_В_Поля_Времени
			(
				&System_Time,		// readonly Framework::SYSTEMTIME * readonly System_Time
				Поля_Времени		// Поля_Времени * readonly Поля_Времени
			);
		}




		uint64
		UTC_В_Виде_Количества_100_Наносекундных_Интервалов_С_1_Января_1601()
		{
			Framework::FILETIME
			File_Time;




			Framework::GetSystemTimeAsFileTime
			(
				&File_Time		// [out] LPFILETIME lpSystemTimeAsFileTime
			);




			readonly
			uint64
			Количество_100_Наносекундных_Интервалов =
			File_Time_В_Количество_100_Наносекундных_Интервалов
			(
				&File_Time		// readonly Framework::FILETIME * readonly File_Time
			);




			return Количество_100_Наносекундных_Интервалов;
		}




		uint64
		UTC_В_Виде_Количества_Микросекунд_С_1_Января_1601()
		{
			readonly
			uint64
			Количество_100_Наносекундных_Интервалов_С_1_Января_1601 =
			UTC_В_Виде_Количества_100_Наносекундных_Интервалов_С_1_Января_1601();




			// 10^(-3) - милли
			// 10^(-6) - микро
			// 10^(-9) - нано
			// 
			// 100*нано = 10^2 * 10^(-9) = 10^(-7)

			readonly
			uint64
			Количество_Микросекунд =
			Количество_100_Наносекундных_Интервалов_С_1_Января_1601 / (10);




			return Количество_Микросекунд;
		}




		uint64
		UTC_В_Виде_Количества_Миллисекунд_С_1_Января_1601()
		{
			readonly
			uint64
			Количество_100_Наносекундных_Интервалов_С_1_Января_1601 =
			UTC_В_Виде_Количества_100_Наносекундных_Интервалов_С_1_Января_1601();




			// 10^(-3) - милли
			// 10^(-6) - микро
			// 10^(-9) - нано
			// 
			// 100*нано = 10^2 * 10^(-9) = 10^(-7)

			readonly
			uint64
			Количество_Миллисекунд =
			Количество_100_Наносекундных_Интервалов_С_1_Января_1601 / (10 * 1000);




			return Количество_Миллисекунд;
		}




		uint64
		UTC_В_Виде_Количества_Секунд_С_1_Января_1601()
		{
			readonly
			uint64
			Количество_100_Наносекундных_Интервалов_С_1_Января_1601 =
			UTC_В_Виде_Количества_100_Наносекундных_Интервалов_С_1_Января_1601();




			// 10^(-3) - милли
			// 10^(-6) - микро
			// 10^(-9) - нано
			// 
			// 100*нано = 10^2 * 10^(-9) = 10^(-7)

			readonly
			uint64
			Количество_Секунд =
			Количество_100_Наносекундных_Интервалов_С_1_Января_1601 / (10 * 1000 * 1000);




			return Количество_Секунд;
		}
	}




	namespace Unix
	{
		// ucrt/corecrt.h: typedef __int64 __time64_t;




		uint64
		Секунды_Utc_С_Начала_Эпохи_Unix()
		{
			// ucrt/time.h: __time64_t __cdecl _time64(__time64_t * _Time);

			readonly
			int64
			Результат =
			Framework::_time64(null);

			if (Результат == (int64)(-1))
			{
				Исключение_Времени Исключение_Времени;

				Исключение_Времени.Сообщение = L"Ошибка в _time64()";

				Исключение_Времени.Errno = *Framework::_errno();

				Исключение_Времени.Файл = __FILEW__;

				Исключение_Времени.Номер_Строки = __LINE__;

				throw Исключение_Времени;
			}




			return (uint64)Результат;
		}




		proc
		Миллисекунды_Utc_С_Начала_Эпохи_Unix(Миллисекунды * readonly Миллисекунды)
		{
			if (Миллисекунды == null)
			{
				Исключение_Времени Исключение_Времени;

				Исключение_Времени.Сообщение = L"Миллисекунды == null";

				Исключение_Времени.Файл = __FILEW__;

				Исключение_Времени.Номер_Строки = __LINE__;

				throw Исключение_Времени;
			}




			struct
			Framework::_timespec64
			Time_Spec;




			readonly
			int
			Результат =
			Framework::_timespec64_get(&Time_Spec, TIME_UTC);

			if (Результат == 0)
			{
				Исключение_Времени Исключение_Времени;

				Исключение_Времени.Сообщение = L"Ошибка в _timespec64_get()";

				Исключение_Времени.Errno = *Framework::_errno();

				Исключение_Времени.Файл = __FILEW__;

				Исключение_Времени.Номер_Строки = __LINE__;

				throw Исключение_Времени;
			}




			Миллисекунды->Секунды = (uint64)Time_Spec.tv_sec;

			Миллисекунды->Миллисекунды = (uint32)Time_Spec.tv_nsec / 1000000;
		}




		uint64
		Миллисекунды_Utc_С_Начала_Эпохи_Unix()
		{
			Миллисекунды Миллисекунды;

			Миллисекунды_Utc_С_Начала_Эпохи_Unix(&Миллисекунды);




			uint64 Результат = 0;

			Результат += Миллисекунды.Секунды * 1000;

			Результат += Миллисекунды.Миллисекунды;




			return Результат;
		}




		proc
		Наносекунды_Utc_С_Начала_Эпохи_Unix(Наносекунды * readonly Наносекунды)
		{
			struct Framework::_timespec64 Time_Spec;




			readonly
			int
			Результат =
			Framework::_timespec64_get(&Time_Spec, TIME_UTC);

			if (Результат == 0)
			{
				Исключение_Времени Исключение_Времени;

				Исключение_Времени.Сообщение = L"Ошибка в _timespec64_get()";

				Исключение_Времени.Errno = *Framework::_errno();

				Исключение_Времени.Файл = __FILEW__;

				Исключение_Времени.Номер_Строки = __LINE__;

				throw Исключение_Времени;
			}




			Наносекунды->Секунды = (uint64)Time_Spec.tv_sec;

			Наносекунды->Наносекунды = (uint32)Time_Spec.tv_nsec;
		}




		proc
		seconds_to_local_time(readonly uint64 Секунды, Поля_Времени_Unix * readonly Поля)
		{
			if (Поля == null)
			{
				Исключение_Времени Исключение_Времени;

				Исключение_Времени.Сообщение = L"Поля == null";

				Исключение_Времени.Файл = __FILEW__;

				Исключение_Времени.Номер_Строки = __LINE__;

				throw Исключение_Времени;
			}




			Framework::__time64_t Time_64;

			Time_64 = Секунды;




			struct Framework::tm Структура;




			readonly
			Framework::errno_t
			Результат =
			Framework::_localtime64_s
			(
				&Структура,		// struct tm * tmDest,
				&Time_64		// __time64_t const * sourceTime
			);

			if (Результат != 0)
			{
				Исключение_Времени Исключение_Времени;

				Исключение_Времени.Сообщение = L"Ошибка в _localtime64_s()";

				Исключение_Времени.Errno = Результат;

				Исключение_Времени.Файл = __FILEW__;

				Исключение_Времени.Номер_Строки = __LINE__;

				throw Исключение_Времени;
			}




			Поля->second = Структура.tm_sec;

			Поля->minute = Структура.tm_min;

			Поля->hour = Структура.tm_hour;

			Поля->day = Структура.tm_mday;

			Поля->month = Структура.tm_mon + 1;

			Поля->year = Структура.tm_year + 1900;
		}




		proc
		seconds_to_greenwich_time(readonly uint64 Секунды, Поля_Времени_Unix * readonly Поля)
		{
			if (Поля == null)
			{
				Исключение_Времени Исключение_Времени;

				Исключение_Времени.Сообщение = L"Поля == null";

				Исключение_Времени.Файл = __FILEW__;

				Исключение_Времени.Номер_Строки = __LINE__;

				throw Исключение_Времени;
			}




			Framework::__time64_t Time_64;

			Time_64 = Секунды;




			struct Framework::tm Структура;




			readonly
			Framework::errno_t
			Результат =
			Framework::_gmtime64_s
			(
				&Структура,		// struct tm * tmDest
				&Time_64		// const __time64_t * sourceTime
			);

			if (Результат != 0)
			{
				Исключение_Времени Исключение_Времени;

				Исключение_Времени.Сообщение = L"Ошибка в _gmtime64_s()";

				Исключение_Времени.Errno = Результат;

				Исключение_Времени.Файл = __FILEW__;

				Исключение_Времени.Номер_Строки = __LINE__;

				throw Исключение_Времени;
			}




			Поля->second = Структура.tm_sec;

			Поля->minute = Структура.tm_min;

			Поля->hour = Структура.tm_hour;

			Поля->day = Структура.tm_mday;

			Поля->month = Структура.tm_mon + 1;

			Поля->year = Структура.tm_year + 1900;
		}
	}
}
