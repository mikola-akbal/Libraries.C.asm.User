#define _CRT_SECURE_NO_WARNINGS




namespace Framework
{
	#ifndef Winsock2_H

		#define Winsock2_H

		#include <winsock2.h>

		#pragma comment(lib, "Ws2_32.lib")

	#endif




	#ifndef Ws2tcpip_H

		#define Ws2tcpip_H

		#include <ws2tcpip.h>

	#endif
}




#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <errno.h>




#include "Generic.h"
#include "errors.h"
#include "strings.h"
#include "Сокет.h"
#include "Строка.h"
#include "Память.h"




generic *
Сокет::operator new(readonly uint Длина_В_Байтах)
{
	return Память::Выделить(Длина_В_Байтах);
}




proc
Сокет::operator delete(generic * readonly Указатель)
{
	if (Указатель == null)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"Указатель == null";

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}




	Память::Освободить(Указатель);
}




Сокет::Сокет
(
	readonly int32 Семья,
	readonly int32 Тип,
	readonly int32 Протокол
)
{
	Описатель =
	Framework::socket
	(
		Семья,			// [in] int af
		Тип,			// [in] int type
		Протокол		// [in] int protocol
	);




	if (Описатель == Недействительный_Описатель)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"Ошибка в socket()";

		Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

		Исключение_Сокета.Параметры_Uint64[0] = Семья;

		Исключение_Сокета.Параметры_Uint64[1] = Тип;

		Исключение_Сокета.Параметры_Uint64[2] = Протокол;

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}
}




Сокет::Сокет()
{
	// Пустой конструктор
	// 
	// Не делает ничего, предназначен для внутреннего использования
}




Сокет::Сокет(readonly Сокет &)
{
	Исключение_Сокета Исключение_Сокета;

	Исключение_Сокета.Сообщение = L"Недействительный конструктор";

	Исключение_Сокета.Файл = __FILEW__;

	Исключение_Сокета.Номер_Строки = __LINE__;

	throw Исключение_Сокета;
}




proc
Сокет::Закрыть()
{
	// Если сокет уже закрыт - не делаем ничего

	if (Описатель == Недействительный_Описатель)
	{
		return;
	}




	readonly
	int
	Результат =
	Framework::closesocket(Описатель);




	if (Результат == 0)
	{
		// Успешно

		Описатель = Недействительный_Описатель;
	}
	else if (Результат == SOCKET_ERROR)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"Ошибка в closesocket()";

		Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

		Исключение_Сокета.Параметры_Указатели[0] = this;

		Исключение_Сокета.Параметры_Uint[0] = Описатель;

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}
	else
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"closesocket() возвратила неожиданный результат";

		Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

		Исключение_Сокета.Параметры_Указатели[0] = this;

		Исключение_Сокета.Параметры_Uint[0] = Описатель;

		Исключение_Сокета.Параметры_Uint64[0] = Результат;

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}
}




proc
Сокет::Назначить_Локальный_Адрес_И_Порт
(
	readonly uint32 Адрес,
	readonly uint16 Порт
)
{
	if (Описатель == Недействительный_Описатель)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"Описатель == Недействительный_Описатель";

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}




	struct
	Framework::sockaddr_in
	Sockaddr_In;

	Память::Обнулить(&Sockaddr_In, length(Sockaddr_In));

	Sockaddr_In.sin_family = AF_INET;

	Sockaddr_In.sin_addr.S_un.S_addr = Строка::Преобразование::Порядок_Байтов::Поменять_На_Обратный(Адрес);

	Sockaddr_In.sin_port = Строка::Преобразование::Порядок_Байтов::Поменять_На_Обратный(Порт);




	readonly
	int
	Результат =
	Framework::bind
	(
		Описатель,										// [in]       SOCKET     s
		(struct Framework::sockaddr*)&Sockaddr_In,		//      const sockaddr * addr
		length(Sockaddr_In)								// [in]       int        namelen
	);




	if (Результат == 0)
	{
		// Успешно
	}
	else if (Результат == SOCKET_ERROR)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"Ошибка в bind()";

		Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

		Исключение_Сокета.Параметры_Указатели[0] = this;

		Исключение_Сокета.Параметры_Указатели[1] = &Sockaddr_In;

		Исключение_Сокета.Параметры_Uint[0] = Описатель;

		Исключение_Сокета.Параметры_Uint64[0] = Адрес;

		Исключение_Сокета.Параметры_Uint64[1] = Порт;

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}
	else
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"bind() возвратила неожиданный результат";

		Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

		Исключение_Сокета.Параметры_Указатели[0] = this;

		Исключение_Сокета.Параметры_Указатели[1] = &Sockaddr_In;

		Исключение_Сокета.Параметры_Uint[0] = Описатель;

		Исключение_Сокета.Параметры_Uint64[0] = Адрес;

		Исключение_Сокета.Параметры_Uint64[1] = Порт;

		Исключение_Сокета.Параметры_Uint64[2] = Результат;

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}
}




proc
Сокет::Прослушивать_Входящие_Соединения
(
	readonly uint32 Максимальная_Длина_Очереди_Входящих_Соединений
)
{
	if (Описатель == Недействительный_Описатель)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"Описатель == Недействительный_Описатель";

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}

	if (Максимальная_Длина_Очереди_Входящих_Соединений > SOMAXCONN)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"Максимальная_Длина_Очереди_Входящих_Соединений > SOMAXCONN";

		Исключение_Сокета.Параметры_Uint64[0] = Максимальная_Длина_Очереди_Входящих_Соединений;

		Исключение_Сокета.Параметры_Uint64[1] = SOMAXCONN;

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}




	readonly
	int
	Результат =
	Framework::listen
	(
		Описатель,												// [in] SOCKET s
		Максимальная_Длина_Очереди_Входящих_Соединений			// [in] int    backlog
	);




	if (Результат == 0)
	{
		// Успешно
	}
	else if (Результат == SOCKET_ERROR)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"Ошибка в listen()";

		Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

		Исключение_Сокета.Параметры_Указатели[0] = this;

		Исключение_Сокета.Параметры_Uint[0] = Описатель;

		Исключение_Сокета.Параметры_Uint64[0] = Максимальная_Длина_Очереди_Входящих_Соединений;

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}
	else
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"listen() возвратила неожиданный результат";

		Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

		Исключение_Сокета.Параметры_Указатели[0] = this;

		Исключение_Сокета.Параметры_Uint[0] = Описатель;

		Исключение_Сокета.Параметры_Uint64[0] = Максимальная_Длина_Очереди_Входящих_Соединений;

		Исключение_Сокета.Параметры_Uint64[1] = Результат;

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}
}




Сокет *
Сокет::Принять_Входящее_Соединение()
{
	if (Описатель == Недействительный_Описатель)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"Описатель == Недействительный_Описатель";

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}




	readonly
	Framework::SOCKET
	Описатель_Соединившегося_Сокета =
	Framework::accept
	(
		Описатель,		// [in]      SOCKET   s
		null,			// [out]     sockaddr *addr
		null			// [in, out] int      *addrlen
	);




	if (Описатель_Соединившегося_Сокета == Недействительный_Описатель)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"Ошибка в accept()";

		Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

		Исключение_Сокета.Параметры_Указатели[0] = this;

		Исключение_Сокета.Параметры_Uint[0] = Описатель;

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}




	Сокет *
	Соединившийся_Сокет =
	new Сокет();




	Соединившийся_Сокет->Описатель = Описатель_Соединившегося_Сокета;




	return Соединившийся_Сокет;
}




proc
Сокет::Отсоединить()
{
	if (Описатель == Недействительный_Описатель)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"Описатель == Недействительный_Описатель";

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}




	readonly
	int
	Результат =
	Framework::shutdown
	(
		Описатель,		// [in] SOCKET s
		SD_BOTH			// [in] int    how
	);




	if (Результат == 0)
	{
		// Успешно
	}
	else if (Результат == SOCKET_ERROR)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"Ошибка в shutdown()";

		Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

		Исключение_Сокета.Параметры_Указатели[0] = this;

		Исключение_Сокета.Параметры_Uint[0] = Описатель;

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}
	else
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"shutdown() возвратила неожиданный результат";

		Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

		Исключение_Сокета.Параметры_Указатели[0] = this;

		Исключение_Сокета.Параметры_Uint[0] = Описатель;

		Исключение_Сокета.Параметры_Uint64[0] = Результат;

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}
}




proc
Сокет::Отправить
(
	readonly byte * readonly Буфер,
	readonly uint32 Длина
)
{
	if (Описатель == Недействительный_Описатель)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"Описатель == Недействительный_Описатель";

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}

	if (Буфер == null)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"Буфер == null";

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}




	// Отправлять нечего, считаем, что отправка совершена

	if (Длина == 0)
	{
		return;
	}




	if (Длина > (uint32)0x7FFFFFFF)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"Длина > 0x7FFFFFFF";

		Исключение_Сокета.Параметры_Указатели[0] = this;

		Исключение_Сокета.Параметры_Uint64[0] = Длина;

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}




	// Один вызов send() может отправить лишь часть данных,
	// поэтому отправляем всю порцию в цикле до конца данных

	uint32 Смещение = 0;

	while (true)
	{
		// Осталось байт для отправки

		readonly uint32 Осталось = Длина - Смещение;




		readonly
		int
		Результат =
		Framework::send
		(
			Описатель,									// [in] SOCKET     s
			(readonly char *)(Буфер + Смещение),		// [in] const char *buf
			Осталось,									// [in] int        len
			0											// [in] int        flags
		);




		if (Результат == SOCKET_ERROR)
		{
			Исключение_Сокета Исключение_Сокета;

			Исключение_Сокета.Сообщение = L"Ошибка в send()";

			Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

			Исключение_Сокета.Параметры_Указатели[0] = this;

			Исключение_Сокета.Параметры_Указатели[1] = Буфер;

			Исключение_Сокета.Параметры_Uint[0] = Описатель;

			Исключение_Сокета.Параметры_Uint64[0] = Длина;

			Исключение_Сокета.Параметры_Uint64[1] = Смещение;

			Исключение_Сокета.Параметры_Uint64[2] = Осталось;

			Исключение_Сокета.Файл = __FILEW__;

			Исключение_Сокета.Номер_Строки = __LINE__;

			throw Исключение_Сокета;
		}

		if (Результат < 0)
		{
			Исключение_Сокета Исключение_Сокета;

			Исключение_Сокета.Сообщение = L"send() возвратила отрицательное количество отправленных байт";

			Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

			Исключение_Сокета.Параметры_Указатели[0] = this;

			Исключение_Сокета.Параметры_Указатели[1] = Буфер;

			Исключение_Сокета.Параметры_Uint[0] = Описатель;

			Исключение_Сокета.Параметры_Uint64[0] = Длина;

			Исключение_Сокета.Параметры_Uint64[1] = Смещение;

			Исключение_Сокета.Параметры_Uint64[2] = Осталось;

			Исключение_Сокета.Параметры_Uint64[3] = (uint64)(int64)Результат;

			Исключение_Сокета.Файл = __FILEW__;

			Исключение_Сокета.Номер_Строки = __LINE__;

			throw Исключение_Сокета;
		}




		// Отправлено 0 байт? Это может быть бесконечный цикл.

		if (Результат == 0)
		{
			Исключение_Сокета Исключение_Сокета;

			Исключение_Сокета.Сообщение = L"send() отправила 0 байт - это может быть бесконечный цикл";

			Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

			Исключение_Сокета.Параметры_Указатели[0] = this;

			Исключение_Сокета.Параметры_Указатели[1] = Буфер;

			Исключение_Сокета.Параметры_Uint[0] = Описатель;

			Исключение_Сокета.Параметры_Uint64[0] = Длина;

			Исключение_Сокета.Параметры_Uint64[1] = Смещение;

			Исключение_Сокета.Параметры_Uint64[2] = Осталось;

			Исключение_Сокета.Файл = __FILEW__;

			Исключение_Сокета.Номер_Строки = __LINE__;

			throw Исключение_Сокета;
		}




		// Отправлено больше, чем просили?

		if ((uint32)Результат > Осталось)
		{
			Исключение_Сокета Исключение_Сокета;

			Исключение_Сокета.Сообщение = L"send() отправила больше, чем просили?";

			Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

			Исключение_Сокета.Параметры_Указатели[0] = this;

			Исключение_Сокета.Параметры_Указатели[1] = Буфер;

			Исключение_Сокета.Параметры_Uint[0] = Описатель;

			Исключение_Сокета.Параметры_Uint64[0] = Длина;

			Исключение_Сокета.Параметры_Uint64[1] = Смещение;

			Исключение_Сокета.Параметры_Uint64[2] = Осталось;

			Исключение_Сокета.Параметры_Uint64[3] = (uint32)Результат;

			Исключение_Сокета.Файл = __FILEW__;

			Исключение_Сокета.Номер_Строки = __LINE__;

			throw Исключение_Сокета;
		}




		// Отправлено корректное количество байт




		Смещение += Результат;




		// Если Смещение указывает чётко на границу массива - всё отправлено

		if (Смещение == Длина)
		{
			// Отправка закончена

			break;
		}




		// Не должно быть, но, на всякий случай, проверяем выход за границу массива

		if (Смещение > Длина)
		{
			Исключение_Сокета Исключение_Сокета;

			Исключение_Сокета.Сообщение = L"Смещение > Длина";

			Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

			Исключение_Сокета.Параметры_Указатели[0] = this;

			Исключение_Сокета.Параметры_Указатели[1] = Буфер;

			Исключение_Сокета.Параметры_Uint[0] = Описатель;

			Исключение_Сокета.Параметры_Uint64[0] = Длина;

			Исключение_Сокета.Параметры_Uint64[1] = Смещение;

			Исключение_Сокета.Параметры_Uint64[2] = Осталось;

			Исключение_Сокета.Параметры_Uint64[3] = (uint32)Результат;

			Исключение_Сокета.Файл = __FILEW__;

			Исключение_Сокета.Номер_Строки = __LINE__;

			throw Исключение_Сокета;
		}
	}
}




uint32
Сокет::Принять
(
	byte * readonly Буфер,
	readonly uint32 Длина
)
{
	if (Описатель == Недействительный_Описатель)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"Описатель == Недействительный_Описатель";

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}

	if (Буфер == null)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"Буфер == null";

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}

	if (Длина == 0)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"Длина == 0";

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}

	if (Длина > (uint32)0x7FFFFFFF)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"Длина > 0x7FFFFFFF";

		Исключение_Сокета.Параметры_Uint64[0] = Длина;

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}




	readonly
	int
	Результат =
	Framework::recv
	(
		Описатель,			// [in]  SOCKET s
		(char *)Буфер,		// [out] char   *buf
		Длина,				// [in]  int    len
		0					// [in]  int    flags
	);




	// If the connection has been gracefully closed, the return value is zero

	if (Результат == 0)
	{
		Соединение_Закрыто Соединение_Закрыто;

		Соединение_Закрыто.Файл = __FILEW__;

		Соединение_Закрыто.Номер_Строки = __LINE__;

		throw Соединение_Закрыто;
	}

	if (Результат == SOCKET_ERROR)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"Ошибка в recv()";

		Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

		Исключение_Сокета.Параметры_Указатели[0] = this;

		Исключение_Сокета.Параметры_Указатели[1] = Буфер;

		Исключение_Сокета.Параметры_Uint[0] = Описатель;

		Исключение_Сокета.Параметры_Uint64[0] = Длина;

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}

	if (Результат < 0)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"recv() возвратила отрицательное количество полученных байт";

		Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

		Исключение_Сокета.Параметры_Указатели[0] = this;

		Исключение_Сокета.Параметры_Указатели[1] = Буфер;

		Исключение_Сокета.Параметры_Uint[0] = Описатель;

		Исключение_Сокета.Параметры_Uint64[0] = Длина;

		Исключение_Сокета.Параметры_Uint64[3] = (uint64)(int64)Результат;

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}




	// Получено больше, чем длина буфера?

	if ((uint32)Результат > Длина)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"recv() получила больше, чем длина буфера?";

		Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

		Исключение_Сокета.Параметры_Указатели[0] = this;

		Исключение_Сокета.Параметры_Указатели[1] = Буфер;

		Исключение_Сокета.Параметры_Uint[0] = Описатель;

		Исключение_Сокета.Параметры_Uint64[0] = Длина;

		Исключение_Сокета.Параметры_Uint64[3] = (uint32)Результат;

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}




	return (uint32)Результат;
}




proc
Сокет::Отправить
(
	readonly uint32 Адрес,
	readonly uint16 Порт,
	readonly byte * readonly Датаграмма,
	readonly uint32 Длина
)
{
	if (Описатель == Недействительный_Описатель)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"Описатель == Недействительный_Описатель";

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}

	if (Датаграмма == null)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"Датаграмма == null";

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}

	if (Длина > (uint32)0x7FFFFFFF)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"Длина > 0x7FFFFFFF";

		Исключение_Сокета.Параметры_Указатели[0] = this;

		Исключение_Сокета.Параметры_Uint64[0] = Длина;

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}




	struct
	Framework::sockaddr_in
	Sockaddr_In;

	Память::Обнулить(&Sockaddr_In, length(Sockaddr_In));

	Sockaddr_In.sin_family = AF_INET;

	Sockaddr_In.sin_addr.S_un.S_addr = Строка::Преобразование::Порядок_Байтов::Поменять_На_Обратный(Адрес);

	Sockaddr_In.sin_port = Строка::Преобразование::Порядок_Байтов::Поменять_На_Обратный(Порт);




	readonly
	int
	Результат =
	Framework::sendto
	(
		Описатель,										// [in] SOCKET         s
		(readonly char *)Датаграмма,					// [in] const char     *buf
		Длина,											// [in] int            len
		0,												// [in] int            flags
		(struct Framework::sockaddr *)&Sockaddr_In,		// [in] const sockaddr *to
		length(Sockaddr_In)								// [in] int            tolen
	);




	if (Результат == SOCKET_ERROR)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"Ошибка в sendto()";

		Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

		Исключение_Сокета.Параметры_Указатели[0] = this;

		Исключение_Сокета.Параметры_Указатели[1] = Датаграмма;

		Исключение_Сокета.Параметры_Указатели[2] = &Sockaddr_In;

		Исключение_Сокета.Параметры_Uint[0] = Описатель;

		Исключение_Сокета.Параметры_Uint64[0] = Длина;

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}

	if (Результат < 0)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"sendto() возвратила отрицательное количество отправленных байт";

		Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

		Исключение_Сокета.Параметры_Указатели[0] = this;

		Исключение_Сокета.Параметры_Указатели[1] = Датаграмма;

		Исключение_Сокета.Параметры_Указатели[2] = &Sockaddr_In;

		Исключение_Сокета.Параметры_Uint[0] = Описатель;

		Исключение_Сокета.Параметры_Uint64[0] = Длина;

		Исключение_Сокета.Параметры_Uint64[3] = (uint64)(int64)Результат;

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}




	// Считаем, что при отправке датаграммы она должна отправится полностью
	// Иначе нарушается структура данных датаграммы

	if ((uint32)Результат != Длина)
	{
		Исключение_Сокета Исключение_Сокета;

		Исключение_Сокета.Сообщение = L"sendto() отправила количество байт, отличающееся от указанного";

		Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

		Исключение_Сокета.Параметры_Указатели[0] = this;

		Исключение_Сокета.Параметры_Указатели[1] = Датаграмма;

		Исключение_Сокета.Параметры_Указатели[2] = &Sockaddr_In;

		Исключение_Сокета.Параметры_Uint[0] = Описатель;

		Исключение_Сокета.Параметры_Uint64[0] = Длина;

		Исключение_Сокета.Параметры_Uint64[3] = (uint32)Результат;

		Исключение_Сокета.Файл = __FILEW__;

		Исключение_Сокета.Номер_Строки = __LINE__;

		throw Исключение_Сокета;
	}




	// Отправлена датаграмма с указанной длиной
}




bool
Сокет::Принять
(
	uint32 * Адрес,
	uint16 * Порт,
	byte * Датаграмма,
	uint32 * Длина
)
{
	socket = socket_swap_handle(socket);

	struct Framework::sockaddr_in from;
	int from_length = length(from);




	int
	Результат =
	Framework::recvfrom
	(
		socket,
		(char *)Датаграмма,
		*Длина,
		0,
		(struct Framework::sockaddr *)&from,
		&from_length
	);




	if(Результат == SOCKET_ERROR){
		int last_error = Framework::WSAGetLastError();

		/* Usual errors - don't report */

		/* Message was too large for buffer and was truncated */
		if(last_error == WSAEMSGSIZE) return false;
		/* Blocking operation was interrupted */
		if(last_error == WSAEINTR) return false;
		/* The network subsystem has failed */
		//if(last_error == WSAENETDOWN) return false;
		/* The socket has been shut down */
		//if(last_error == WSAESHUTDOWN) return false;
		/* Connection was forcibly closed by the remote host */
		//if(last_error == WSAECONNRESET) return false;

		error_wsa();
		error("socket_receive_from() - error in Framework::recvfrom()");
		return false;
	}

	/* Only IPv4 must arrive */

	if(from_length != length(from)){
		error("socket_receive_from() - strange: packet with different \"from_length\" came. from_length = ", from_length);
		return false;
	}

	if(from.sin_family != AF_INET){
		error("socket_receive_from() - strange: packet with different Адрес family came. sin_family = ", from.sin_family);
		return false;
	}

	*Длина = Результат;
	*Адрес = from.sin_addr.S_un.S_addr;
	*Порт = from.sin_port;
	return true;
}





namespace Сокет_Prev
{


	proc
	socket_get_local_Адрес_and_port(Описатель_Сокета socket, uint32 * Адрес, uint16 * Порт)
	{
		struct Framework::sockaddr_in Sockaddr_In;
		int Длина = length(Sockaddr_In);

		int Результат =
		Framework::getsockname
		(
			(Framework::SOCKET)socket,
			(struct Framework::sockaddr *)&Sockaddr_In,
			&Длина
		);

		// If no error occurs, getsockname returns zero
		if (Результат == 0)
		{
			if (Sockaddr_In.sin_family != AF_INET)
			{
				throw "socket_get_local_Адрес_and_port() - Реализовано только для IPv4";
			}

			*Адрес = Sockaddr_In.sin_addr.S_un.S_addr;
			*Порт = Sockaddr_In.sin_port;

			return;
		}
		//Otherwise, a value of SOCKET_ERROR is returned,
		// and a specific error code can be retrieved by calling WSAGetLastError
		else if (Результат == SOCKET_ERROR)
		{
			error_wsa();
			throw "socket_get_local_Адрес_and_port() - SOCKET_ERROR";
		}
		else
		{
			throw "socket_get_local_Адрес_and_port() - неизвестный результат";
		}
	}




	proc
	socket_get_remote_Адрес_and_port(Описатель_Сокета socket, uint32 * Адрес, uint16 * Порт)
	{
		struct Framework::sockaddr_in Sockaddr_In;
		int Длина = length(Sockaddr_In);

		int Результат =
		Framework::getpeername
		(
			(Framework::SOCKET)socket,
			(struct Framework::sockaddr *)&Sockaddr_In,
			&Длина
		);

		// If no error occurs, getsockname returns zero
		if (Результат == 0)
		{
			if (Sockaddr_In.sin_family != AF_INET)
			{
				throw "socket_get_remote_Адрес_and_port() - Реализовано только для IPv4";
			}

			*Адрес = Sockaddr_In.sin_addr.S_un.S_addr;
			*Порт = Sockaddr_In.sin_port;

			return;
		}
		//Otherwise, a value of SOCKET_ERROR is returned,
		// and a specific error code can be retrieved by calling WSAGetLastError
		else if (Результат == SOCKET_ERROR)
		{
			error_wsa();
			throw "socket_get_remote_Адрес_and_port() - SOCKET_ERROR";
		}
		else
		{
			throw "socket_get_remote_Адрес_and_port() - неизвестный результат";
		}
	}





	bool
	string_to_Адрес(readonly char * string, uint32 * Адрес){
		readonly uint buffer_length = 5;
		char buffer[buffer_length];

		for(uint index = 0; index < 4; index++){
			readonly char * dot_end;
			if(index == 3) dot_end = Framework::strchr(string, 0);
			else dot_end = Framework::strchr(string, '.');

			if(!dot_end) return false;

			uint Длина = dot_end - string;
			if(Длина == 0 || Длина > 3) return false;

			for(uint i = 0; i < Длина; i++){
				char character = string[i];
				if(!Framework::isdigit(character)) return false;
				buffer[i] = character;
			}
			buffer[Длина] = 0;

			int number = Framework::atoi(buffer);
			if(number > 255) return false;

			*((uint8 *)Адрес + index) = (uint8)number;

			string = dot_end + 1;
		}

		return true;
	}





	bool
	Адрес_to_string(readonly uint32 Адрес, char * string, readonly uint string_buffer_length){
		if(string_buffer_length == 0) return false;

		string[0] = 0;

		readonly uint buffer_length = 20;
		char buffer[buffer_length];

		for(uint index = 0; index < 4; index++){
			uint8 current = *((uint8 *)&Адрес + index);
			Framework::_itoa(current, buffer, 10);
			buffer[buffer_length - 1] = 0;

			if(!char_append(string, string_buffer_length, buffer)){
				error("Адрес_to_string(char *) - error in char_append() - 1");
				return false;
			}

			if(index != 3){
				if(!char_append(string, string_buffer_length, ".")){
					error("Адрес_to_string(char *) - error in char_append() - 2");
					return false;
				}
			}
		}

		return true;
	}





	bool
	string_to_port(readonly char * string, uint16 * Порт){
		uint string_length = Framework::strlen(string);

		if(string_length == 0 || string_length > 5) return false;
		for(uint i = 0; i < string_length; i++) if(!Framework::isdigit(string[i])) return false;

		int number = Framework::atoi(string);
		if(number > 65535) return false;

		*Порт = swap16((uint16)number);
		return true;
	}





	bool
	port_to_string(readonly uint16 Порт, char * string, readonly uint string_buffer_length){
		if(string_buffer_length < 6){
			error("port_to_string(char *) - string_buffer_length can be not enough for conversion. string_buffer_length = ", string_buffer_length);
			return false;
		}

		Framework::_itoa(swap16(Порт), string, 10);
		string[string_buffer_length - 1] = 0;

		return true;
	}





	bool
	string_to_Адрес(readonly wchar_t * string, uint32 * Адрес){
		readonly uint buffer_length = 5;
		wchar_t buffer[buffer_length];

		for(uint index = 0; index < 4; index++){
			readonly wchar_t * dot_end;
			if(index == 3) dot_end = Framework::wcschr(string, 0);
			else dot_end = Framework::wcschr(string, L'.');

			if(!dot_end) return false;

			uint Длина = dot_end - string;
			if(Длина == 0 || Длина > 3) return false;

			for(uint i = 0; i < Длина; i++){
				wchar_t character = string[i];
				if(!Framework::iswdigit(character)) return false;
				buffer[i] = character;
			}
			buffer[Длина] = 0;

			int number = Framework::_wtoi(buffer);
			if(number > 255) return false;

			*((uint8 *)Адрес + index) = (uint8)number;

			string = dot_end + 1;
		}

		return true;
	}





	bool
	Адрес_to_string(readonly uint32 Адрес, wchar_t * string, readonly uint string_buffer_length){
		if(string_buffer_length == 0) return false;

		string[0] = 0;

		readonly uint buffer_length = 20;
		wchar_t buffer[buffer_length];

		for(uint index = 0; index < 4; index++){
			uint8 current = *((uint8 *)&Адрес + index);
			Framework::_itow(current, buffer, 10);
			buffer[buffer_length - 1] = 0;

			if(!wchar_t_append(string, string_buffer_length, buffer)){
				error("Адрес_to_string(wchar_t *) - error in wchar_t_append() - 1");
				return false;
			}

			if(index != 3){
				if(!wchar_t_append(string, string_buffer_length, L".")){
					error("Адрес_to_string(wchar_t *) - error in wchar_t_append() - 2");
					return false;
				}
			}
		}

		return true;
	}





	bool
	string_to_port(readonly wchar_t * string, uint16 * Порт){
		uint string_length = Framework::wcslen(string);

		if(string_length == 0 || string_length > 5) return false;
		for(uint i = 0; i < string_length; i++) if(!Framework::iswdigit(string[i])) return false;

		int number = Framework::_wtoi(string);
		if(number > 65535) return false;

		*Порт = swap16((uint16)number);
		return true;
	}





	bool
	port_to_string(readonly uint16 Порт, wchar_t * string, readonly uint string_buffer_length){
		if(string_buffer_length < 6){
			error("port_to_string(wchar_t *) - string_buffer_length can be not enough for conversion. string_buffer_length = ", string_buffer_length);
			return false;
		}

		Framework::_itow(swap16(Порт), string, 10);
		string[string_buffer_length - 1] = 0;

		return true;
	}




	static
	bool
	initialized = false;




	bool
	sockets_initialize()
	{
		if(initialized) return true;

		Framework::WSADATA wsadata;
		int wsa_Результат = Framework::WSAStartup(0x0202, &wsadata);
		if(wsa_Результат == 0){
			initialized = true;
			return true;
		}

		error_wsa();
		error("sockets_initialize() - error in Framework::WSAStartup()");
		return false;
	}





	bool
	sockets_release()
	{
		if(!initialized) return true;

		int wsa_Результат = Framework::WSACleanup();
		if(wsa_Результат == 0){
			initialized = false;
			return true;
		}

		error_wsa();
		error("sockets_release() - error in Framework::WSACleanup()");
		return false;
	}
}
