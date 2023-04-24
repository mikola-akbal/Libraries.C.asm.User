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




namespace Сокет
{
	/// <summary>
	/// То же, что INVALID_SOCKET
	/// </summary>
	/// 
	/// <remarks>
	/// INVALID_SOCKET расширяется в (SOCKET)(~0)
	/// </remarks>
	#define INVALID_SOCKET_ ((Описатель_Сокета)(sint)(-1))




	// Функция socket() может возвращать 0 в качестве описателя сокета.
	// Для использующего кода это неудобно.
	// Использующему коду в качестве маркера несозданного сокета удобно иметь null.
	// 
	// Если внутренний описатель сокета равен 0,
	// предоставляем использующему коду вакантное значение INVALID_SOCKET.
	// 
	// Если передан интерфейсный описатель сокета, равный INVALID_SOCKET,
	// заменяем его обратно на 0.
	// 
	// Реализация модуля от этого решения несколько усложняется,
	// зато модуль имеет более удобный дружественный интерфейс.




	/// <summary>
	/// Преобразует внутренний описатель сокета в интерфейсный
	/// </summary>
	static
	Описатель_Сокета
	Преобразовать_Внутренний_Описатель_Сокета_В_Интерфейсный(readonly Описатель_Сокета Внутренний_Описатель_Сокета)
	{
		if (Внутренний_Описатель_Сокета == 0)
		{
			return INVALID_SOCKET_;
		}
		else if (Внутренний_Описатель_Сокета == INVALID_SOCKET_)
		{
			Исключение_Сокета Исключение_Сокета;

			Исключение_Сокета.Сообщение = L"INVALID_SOCKET не может быть преобразован в интерфейсный описатель сокета";

			Исключение_Сокета.Файл = __FILEW__;

			Исключение_Сокета.Номер_Строки = __LINE__;

			throw Исключение_Сокета;
		}
		else
		{
			return Внутренний_Описатель_Сокета;
		}
	}




	/// <summary>
	/// Преобразует интерфейсный описатель сокета во внутренний
	/// </summary>
	static
	Описатель_Сокета
	Преобразовать_Интерфейсный_Описатель_Сокета_Во_Внутренний(readonly Описатель_Сокета Интерфейсный_Описатель_Сокета)
	{
		if (Интерфейсный_Описатель_Сокета == INVALID_SOCKET_)
		{
			return 0;
		}
		else if (Интерфейсный_Описатель_Сокета == 0)
		{
			Исключение_Сокета Исключение_Сокета;

			Исключение_Сокета.Сообщение = L"0 не может быть преобразован во внутренний описатель сокета";

			Исключение_Сокета.Файл = __FILEW__;

			Исключение_Сокета.Номер_Строки = __LINE__;

			throw Исключение_Сокета;
		}
		else
		{
			return Интерфейсный_Описатель_Сокета;
		}
	}




	Описатель_Сокета
	Создать
	(
		readonly int32 Семья,
		readonly int32 Тип,
		readonly int32 Протокол
	)
	{
		readonly
		Сокет::Описатель_Сокета
		Описатель_Сокета =
		(Сокет::Описатель_Сокета)
		Framework::socket
		(
			Семья,			// [in] int af
			Тип,			// [in] int type
			Протокол		// [in] int protocol
		);




		if (Описатель_Сокета == INVALID_SOCKET_)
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




		return Преобразовать_Внутренний_Описатель_Сокета_В_Интерфейсный(Описатель_Сокета);
	}




	proc
	Закрыть(Описатель_Сокета Описатель_Сокета)
	{
		if (Описатель_Сокета == null)
		{
			Исключение_Сокета Исключение_Сокета;

			Исключение_Сокета.Сообщение = L"Описатель_Сокета == null";

			Исключение_Сокета.Файл = __FILEW__;

			Исключение_Сокета.Номер_Строки = __LINE__;

			throw Исключение_Сокета;
		}




		Описатель_Сокета = Преобразовать_Интерфейсный_Описатель_Сокета_Во_Внутренний(Описатель_Сокета);




		readonly
		int
		Результат =
		Framework::closesocket(Описатель_Сокета);




		if (Результат == 0)
		{
			// Ошибки нет
		}
		else if (Результат == SOCKET_ERROR)
		{
			Исключение_Сокета Исключение_Сокета;

			Исключение_Сокета.Сообщение = L"Ошибка в closesocket()";

			Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

			Исключение_Сокета.Параметры_Uint[0] = Описатель_Сокета;

			Исключение_Сокета.Файл = __FILEW__;

			Исключение_Сокета.Номер_Строки = __LINE__;

			throw Исключение_Сокета;
		}
		else
		{
			Исключение_Сокета Исключение_Сокета;

			Исключение_Сокета.Сообщение = L"closesocket() возвратила неожиданный результат";

			Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

			Исключение_Сокета.Параметры_Uint[0] = Описатель_Сокета;

			Исключение_Сокета.Параметры_Uint64[0] = Результат;

			Исключение_Сокета.Файл = __FILEW__;

			Исключение_Сокета.Номер_Строки = __LINE__;

			throw Исключение_Сокета;
		}
	}




	proc
	Назначить_Локальный_Адрес_И_Порт
	(
		Описатель_Сокета Описатель_Сокета,
		readonly uint32 Адрес,
		readonly uint16 Порт
	)
	{
		if (Описатель_Сокета == null)
		{
			Исключение_Сокета Исключение_Сокета;

			Исключение_Сокета.Сообщение = L"Описатель_Сокета == null";

			Исключение_Сокета.Файл = __FILEW__;

			Исключение_Сокета.Номер_Строки = __LINE__;

			throw Исключение_Сокета;
		}




		Описатель_Сокета = Преобразовать_Интерфейсный_Описатель_Сокета_Во_Внутренний(Описатель_Сокета);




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
			Описатель_Сокета,								// [in]       SOCKET     s
			(struct Framework::sockaddr *)&Sockaddr_In,		//      const sockaddr * addr
			length(Sockaddr_In)								// [in]       int        namelen
		);




		if (Результат == 0)
		{
			// Ошибки нет
		}
		else if (Результат == SOCKET_ERROR)
		{
			Исключение_Сокета Исключение_Сокета;

			Исключение_Сокета.Сообщение = L"Ошибка в bind()";

			Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

			Исключение_Сокета.Параметры_Uint[0] = Описатель_Сокета;

			Исключение_Сокета.Параметры_Указатели[0] = &Sockaddr_In;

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

			Исключение_Сокета.Параметры_Uint[0] = Описатель_Сокета;

			Исключение_Сокета.Параметры_Указатели[0] = &Sockaddr_In;

			Исключение_Сокета.Параметры_Uint64[0] = Адрес;

			Исключение_Сокета.Параметры_Uint64[1] = Порт;

			Исключение_Сокета.Параметры_Uint64[2] = Результат;

			Исключение_Сокета.Файл = __FILEW__;

			Исключение_Сокета.Номер_Строки = __LINE__;

			throw Исключение_Сокета;
		}
	}




	proc
	Прослушивать
	(
		Описатель_Сокета Описатель_Сокета,
		readonly uint32 Максимальная_Длина_Очереди_Входящих_Подключений
	)
	{
		if (Описатель_Сокета == null)
		{
			Исключение_Сокета Исключение_Сокета;

			Исключение_Сокета.Сообщение = L"Описатель_Сокета == null";

			Исключение_Сокета.Файл = __FILEW__;

			Исключение_Сокета.Номер_Строки = __LINE__;

			throw Исключение_Сокета;
		}

		if (Максимальная_Длина_Очереди_Входящих_Подключений > SOMAXCONN)
		{
			Исключение_Сокета Исключение_Сокета;

			Исключение_Сокета.Сообщение = L"Максимальная_Длина_Очереди_Входящих_Подключений > SOMAXCONN";

			Исключение_Сокета.Параметры_Uint64[0] = Максимальная_Длина_Очереди_Входящих_Подключений;

			Исключение_Сокета.Параметры_Uint64[1] = SOMAXCONN;

			Исключение_Сокета.Файл = __FILEW__;

			Исключение_Сокета.Номер_Строки = __LINE__;

			throw Исключение_Сокета;
		}




		Описатель_Сокета = Преобразовать_Интерфейсный_Описатель_Сокета_Во_Внутренний(Описатель_Сокета);




		readonly
		int
		Результат =
		Framework::listen
		(
			Описатель_Сокета,										// [in] SOCKET s
			Максимальная_Длина_Очереди_Входящих_Подключений			// [in] int    backlog
		);




		if (Результат == 0)
		{
			// Ошибки нет
		}
		else if (Результат == SOCKET_ERROR)
		{
			Исключение_Сокета Исключение_Сокета;

			Исключение_Сокета.Сообщение = L"Ошибка в listen()";

			Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

			Исключение_Сокета.Параметры_Uint[0] = Описатель_Сокета;

			Исключение_Сокета.Параметры_Uint64[0] = Максимальная_Длина_Очереди_Входящих_Подключений;

			Исключение_Сокета.Файл = __FILEW__;

			Исключение_Сокета.Номер_Строки = __LINE__;

			throw Исключение_Сокета;
		}
		else
		{
			Исключение_Сокета Исключение_Сокета;

			Исключение_Сокета.Сообщение = L"listen() возвратила неожиданный результат";

			Исключение_Сокета.WSAGetLastError = Framework::WSAGetLastError();

			Исключение_Сокета.Параметры_Uint[0] = Описатель_Сокета;

			Исключение_Сокета.Параметры_Uint64[0] = Максимальная_Длина_Очереди_Входящих_Подключений;

			Исключение_Сокета.Параметры_Uint64[1] = Результат;

			Исключение_Сокета.Файл = __FILEW__;

			Исключение_Сокета.Номер_Строки = __LINE__;

			throw Исключение_Сокета;
		}
	}




	Описатель_Сокета
	Принять_Входящее_Соединение(Описатель_Сокета Описатель_Сокета)
	{
		if (Описатель_Сокета == null)
		{
			Исключение_Сокета Исключение_Сокета;

			Исключение_Сокета.Сообщение = L"Описатель_Сокета == null";

			Исключение_Сокета.Файл = __FILEW__;

			Исключение_Сокета.Номер_Строки = __LINE__;

			throw Исключение_Сокета;
		}




		Описатель_Сокета = Преобразовать_Интерфейсный_Описатель_Сокета_Во_Внутренний(Описатель_Сокета);




		Framework::SOCKET
		Подключившийся_Сокет =
		Framework::accept
		(
			Описатель_Сокета,
			null,
			null
		);

		if (Подключившийся_Сокет == INVALID_SOCKET_) {
			error_wsa();
			error(L"socket_accept() - Ошибка при вызове Framework::accept()");

			return null;
		}

		return socket_swap_handle(Подключившийся_Сокет);
	}




	bool
	socket_disconnect(Описатель_Сокета socket) {
		socket = socket_swap_handle(socket);

		int Результат =
		Framework::shutdown
		(
			(Framework::SOCKET)socket,
			SD_BOTH
		);

		if(Результат == 0)
		{
			return true;
		}

		if (Результат == SOCKET_ERROR)
		{
			error_wsa();
			error(L"socket_disconnect() - Ошибка при вызове Framework::shutdown()");

			return false;
		}

		error_wsa();
		error(L"socket_disconnect() - Ошибка при вызове Framework::shutdown() - unknown code");

		return false;
	}





	bool
	socket_send(Описатель_Сокета socket, readonly byte * data, readonly uint32 Length) {
		socket = socket_swap_handle(socket);

		// Отправлять нечего, считаем, что отправка совершена
		if(Length == 0)
		{
			return true;
		}

		if(Length > 0x7FFFFFFF)
		{
			error("socket_send() - Length слишком велико. Length = ", Length);
			return false;
		}




		// Framework::send() может отправить лишь часть данных, поэтому отправляем всю порцию в цикле до конца данных
		uint32 Смещение = 0;

		while(true){
			// Осталось байт для отправки
			uint32 Осталось = Length - Смещение;

			int Результат =
			Framework::send
			(
				(Framework::SOCKET)socket,
				(char *)(data + Смещение),
				Осталось,
				0
			);

			if(Результат == SOCKET_ERROR)
			{
				error_wsa();
				error("socket_send() - ошибка в Framework::send()");
				return false;
			}

			if (Результат < 0)
			{
				error_wsa();
				error("socket_send() - ошибка в Framework::send(): Результат < 0. Результат = ", Результат);
				return false;
			}

			// Отправлено 0 байт? Это может быть бесконечный цикл.
			if (Результат == 0)
			{
				error_wsa();
				error("socket_send() - ошибка в Framework::send(): Результат == 0.");
				return false;
			}

			// Отправлено больше, чем просили?
			if ((uint32)Результат > Осталось)
			{
				error_wsa();
				error("socket_send() - ошибка в Framework::send(): Отправлено больше, чем просили.");
				return false;
			}




			Смещение += Результат;

			if(Смещение >= Length)
			{
				break;
			}
		}

		return true;
	}




	bool
	socket_receive(Описатель_Сокета socket, byte * buffer, uint32 * Length) {
		socket = socket_swap_handle(socket);

		if (buffer == null)
		{
			error("socket_receive() - buffer == null");
			return false;
		}

		if (Length == null)
		{
			error("socket_receive() - Length == null");
			return false;
		}

		if (*Length == 0)
		{
			error("socket_receive() - *Length == 0");
			return false;
		}

		if (*Length > 0x7FFFFFFF)
		{
			error("socket_receive() - *Length слишком велико. *Length = ", *Length);
			return false;
		}




		int Результат =
		Framework::recv
		(
			(Framework::SOCKET)socket,
			(char *)buffer,
			*Length,
			0
		);

		// If the connection has been gracefully closed, the return value is zero.
		if(Результат == 0)
		{
			return false;
		}

		if (Результат == SOCKET_ERROR)
		{
			error_wsa();
			error("socket_receive() - ошибка в Framework::recv()");
			return false;
		}

		if (Результат < 0)
		{
			error_wsa();
			error("socket_receive() - ошибка в Framework::recv(): Результат < 0. Результат = ", Результат);
			return false;
		}




		*Length = Результат;

		return true;
	}




	proc
	socket_get_local_address_and_port(Описатель_Сокета socket, uint32 * Адрес, uint16 * Порт)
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
				throw "socket_get_local_address_and_port() - Реализовано только для IPv4";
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
			throw "socket_get_local_address_and_port() - SOCKET_ERROR";
		}
		else
		{
			throw "socket_get_local_address_and_port() - неизвестный результат";
		}
	}




	proc
	socket_get_remote_address_and_port(Описатель_Сокета socket, uint32 * Адрес, uint16 * Порт)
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
				throw "socket_get_remote_address_and_port() - Реализовано только для IPv4";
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
			throw "socket_get_remote_address_and_port() - SOCKET_ERROR";
		}
		else
		{
			throw "socket_get_remote_address_and_port() - неизвестный результат";
		}
	}




	bool
	socket_send_to(Описатель_Сокета socket, readonly uint32 address, readonly uint16 port, readonly byte * datagram, readonly uint32 Length){
		socket = socket_swap_handle(socket);

		struct Framework::sockaddr_in to;
		to.sin_family = AF_INET;
		to.sin_addr.S_un.S_addr = address;
		to.sin_port = port;
		*(uint64 *)to.sin_zero = 0;

		int
		result =
		Framework::sendto
		(
			(Framework::SOCKET)socket,
			(readonly char *)datagram,
			Length,
			0,
			(struct Framework::sockaddr *)&to, length(to)
		);

		if(result == Length) return true;

		if(result == SOCKET_ERROR){
			error_wsa();
			error("socket_send_to() - error in Framework::sendto()");
			return false;
		}

		error("socket_send_to() - Framework::sendto() - bytes sent and requested are different. sent = ", result);
		error("socket_send_to() - requested = ", Length);
		return false;
	}





	bool
	socket_receive_from(Описатель_Сокета socket, uint32 * address, uint16 * port, byte * datagram, uint32 * Length)
	{
		socket = socket_swap_handle(socket);

		struct Framework::sockaddr_in from;
		int from_length = length(from);

		int
		result =
		Framework::recvfrom
		(
			(Framework::SOCKET)socket,
			(char *)datagram,
			*Length,
			0,
			(struct Framework::sockaddr *)&from,
			&from_length
		);

		if(result == SOCKET_ERROR){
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
			error("socket_receive_from() - strange: packet with different address family came. sin_family = ", from.sin_family);
			return false;
		}

		*Length = result;
		*address = from.sin_addr.S_un.S_addr;
		*port = from.sin_port;
		return true;
	}





	bool
	string_to_address(readonly char * string, uint32 * address){
		readonly uint buffer_length = 5;
		char buffer[buffer_length];

		for(uint index = 0; index < 4; index++){
			readonly char * dot_end;
			if(index == 3) dot_end = Framework::strchr(string, 0);
			else dot_end = Framework::strchr(string, '.');

			if(!dot_end) return false;

			uint Length = dot_end - string;
			if(Length == 0 || Length > 3) return false;

			for(uint i = 0; i < Length; i++){
				char character = string[i];
				if(!Framework::isdigit(character)) return false;
				buffer[i] = character;
			}
			buffer[Length] = 0;

			int number = Framework::atoi(buffer);
			if(number > 255) return false;

			*((uint8 *)address + index) = (uint8)number;

			string = dot_end + 1;
		}

		return true;
	}





	bool
	address_to_string(readonly uint32 address, char * string, readonly uint string_buffer_length){
		if(string_buffer_length == 0) return false;

		string[0] = 0;

		readonly uint buffer_length = 20;
		char buffer[buffer_length];

		for(uint index = 0; index < 4; index++){
			uint8 current = *((uint8 *)&address + index);
			Framework::_itoa(current, buffer, 10);
			buffer[buffer_length - 1] = 0;

			if(!char_append(string, string_buffer_length, buffer)){
				error("address_to_string(char *) - error in char_append() - 1");
				return false;
			}

			if(index != 3){
				if(!char_append(string, string_buffer_length, ".")){
					error("address_to_string(char *) - error in char_append() - 2");
					return false;
				}
			}
		}

		return true;
	}





	bool
	string_to_port(readonly char * string, uint16 * port){
		uint string_length = Framework::strlen(string);

		if(string_length == 0 || string_length > 5) return false;
		for(uint i = 0; i < string_length; i++) if(!Framework::isdigit(string[i])) return false;

		int number = Framework::atoi(string);
		if(number > 65535) return false;

		*port = swap16((uint16)number);
		return true;
	}





	bool
	port_to_string(readonly uint16 port, char * string, readonly uint string_buffer_length){
		if(string_buffer_length < 6){
			error("port_to_string(char *) - string_buffer_length can be not enough for conversion. string_buffer_length = ", string_buffer_length);
			return false;
		}

		Framework::_itoa(swap16(port), string, 10);
		string[string_buffer_length - 1] = 0;

		return true;
	}





	bool
	string_to_address(readonly wchar_t * string, uint32 * address){
		readonly uint buffer_length = 5;
		wchar_t buffer[buffer_length];

		for(uint index = 0; index < 4; index++){
			readonly wchar_t * dot_end;
			if(index == 3) dot_end = Framework::wcschr(string, 0);
			else dot_end = Framework::wcschr(string, L'.');

			if(!dot_end) return false;

			uint Length = dot_end - string;
			if(Length == 0 || Length > 3) return false;

			for(uint i = 0; i < Length; i++){
				wchar_t character = string[i];
				if(!Framework::iswdigit(character)) return false;
				buffer[i] = character;
			}
			buffer[Length] = 0;

			int number = Framework::_wtoi(buffer);
			if(number > 255) return false;

			*((uint8 *)address + index) = (uint8)number;

			string = dot_end + 1;
		}

		return true;
	}





	bool
	address_to_string(readonly uint32 address, wchar_t * string, readonly uint string_buffer_length){
		if(string_buffer_length == 0) return false;

		string[0] = 0;

		readonly uint buffer_length = 20;
		wchar_t buffer[buffer_length];

		for(uint index = 0; index < 4; index++){
			uint8 current = *((uint8 *)&address + index);
			Framework::_itow(current, buffer, 10);
			buffer[buffer_length - 1] = 0;

			if(!wchar_t_append(string, string_buffer_length, buffer)){
				error("address_to_string(wchar_t *) - error in wchar_t_append() - 1");
				return false;
			}

			if(index != 3){
				if(!wchar_t_append(string, string_buffer_length, L".")){
					error("address_to_string(wchar_t *) - error in wchar_t_append() - 2");
					return false;
				}
			}
		}

		return true;
	}





	bool
	string_to_port(readonly wchar_t * string, uint16 * port){
		uint string_length = Framework::wcslen(string);

		if(string_length == 0 || string_length > 5) return false;
		for(uint i = 0; i < string_length; i++) if(!Framework::iswdigit(string[i])) return false;

		int number = Framework::_wtoi(string);
		if(number > 65535) return false;

		*port = swap16((uint16)number);
		return true;
	}





	bool
	port_to_string(readonly uint16 port, wchar_t * string, readonly uint string_buffer_length){
		if(string_buffer_length < 6){
			error("port_to_string(wchar_t *) - string_buffer_length can be not enough for conversion. string_buffer_length = ", string_buffer_length);
			return false;
		}

		Framework::_itow(swap16(port), string, 10);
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
		int wsa_result = Framework::WSAStartup(0x0202, &wsadata);
		if(wsa_result == 0){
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

		int wsa_result = Framework::WSACleanup();
		if(wsa_result == 0){
			initialized = false;
			return true;
		}

		error_wsa();
		error("sockets_release() - error in Framework::WSACleanup()");
		return false;
	}
}
