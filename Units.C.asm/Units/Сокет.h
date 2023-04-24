#pragma once




#include "Generic.h"
#include "Исключение.h"




/// <summary>
/// Сокет
/// </summary>
namespace Сокет
{
	/// <summary>
	/// Исключение сокета
	/// </summary>
	class Исключение_Сокета : public Исключение
	{
		public: Исключение_Сокета() : Исключение()
		{
			Имя_Типа = L"Исключение_Сокета";
		}
	};




	/// <summary>
	/// Описатель сокета
	/// </summary>
	/// 
	/// <remarks>
	/// winsock2.h:
	/// 
	/// typedef UINT_PTR SOCKET;
	/// 
	/// 
	/// 
	/// 
	/// BaseTsd.h:
	/// 
	/// #if defined(_WIN64)
	///     typedef unsigned __int64 UINT_PTR;
	/// #else
	///     typedef unsigned int UINT_PTR;
	/// #endif
	/// 
	/// 
	/// 
	/// 
	/// A unsigned integer type for pointer precision.
	/// Use when casting a pointer to an integer to perform pointer arithmetic.
	/// 
	/// 
	/// 
	/// 
	/// Windows Sockets handles have no restrictions,
	/// other than that the value INVALID_SOCKET is not a valid socket.
	/// 
	/// Socket handles may take any value in the range 0 to INVALID_SOCKET–1.
	/// 
	/// 
	/// 
	/// 
	/// Этот модуль предоставляет использующему коду удобный, специально адаптированный, описатель сокета.
	/// Описатель, который возвращает функция Создать(), гарантированно не равен null.
	/// Это позволяет использовать null в качестве маркера несозданного сокета.
	/// </remarks>
	typedef uint Описатель_Сокета;




	/// <summary>
	/// Семья сокета
	/// </summary>
	namespace Семья
	{
		/// <summary>
		/// IPv4 - протокол Интернет, версия 4
		/// </summary>
		/// 
		/// <remarks>
		/// ws2def.h:
		/// 
		/// #define AF_INET 2
		/// </remarks>
		readonly int32 IPv4 = 2;




		/// <summary>
		/// IPv6 - протокол Интернет, версия 6
		/// </summary>
		/// 
		/// <remarks>
		/// ws2def.h:
		/// 
		/// #define AF_INET6 23
		/// </remarks>
		readonly int32 IPv6 = 23;
	}




	/// <summary>
	/// Тип сокета
	/// </summary>
	namespace Тип
	{
		/// <summary>
		/// Потоковый тип сокета
		/// </summary>
		/// 
		/// <remarks>
		/// WinSock2.h:
		/// 
		/// #define SOCK_STREAM 1
		/// </remarks>
		readonly int32 Поток = 1;




		/// <summary>
		/// Датаграммный тип сокета
		/// </summary>
		/// 
		/// <remarks>
		/// WinSock2.h:
		/// 
		/// #define SOCK_DGRAM 2
		/// </remarks>
		readonly int32 Датаграмма = 2;
	}




	/// <summary>
	/// Протокол сокета
	/// </summary>
	namespace Протокол
	{
		/// <summary>
		/// TCP
		/// </summary>
		/// 
		/// <remarks>
		/// ws2def.h:
		/// 
		/// enum IPPROTO::IPPROTO_TCP = 6
		/// </remarks>
		readonly int32 TCP = 6;




		/// <summary>
		/// TCP
		/// </summary>
		/// 
		/// <remarks>
		/// ws2def.h:
		/// 
		/// enum IPPROTO::IPPROTO_UDP = 17
		/// </remarks>
		readonly int32 UDP = 17;
	}




	/// <summary>
	/// Создаёт сокет и возвращает описатель сокета.
	/// 
	/// В случае ошибки выбрасывает Исключение_Сокета.
	/// </summary>
	/// 
	/// <param name="Семья">Семья сокета</param>
	/// <param name="Тип">Тип сокета</param>
	/// <param name="Протокол">Протокол сокета</param>
	/// 
	/// <returns>
	/// Описатель сокета, который гарантированно не равен null.
	/// </returns>
	Описатель_Сокета
	Создать
	(
		readonly int32 Семья,
		readonly int32 Тип,
		readonly int32 Протокол
	);




	/// <summary>
	/// Закрывает сокет.
	/// 
	/// В случае ошибки выбрасывает Исключение_Сокета.
	/// </summary>
	proc
	Закрыть(Описатель_Сокета Описатель_Сокета);




	/// <summary>
	/// Привязывает сокет к локальному адресу IPv4 и порту
	/// </summary>
	/// 
	/// <param name="Адрес">Адрес IPv4, обычный порядок байтов</param>
	/// <param name="Порт">Порт, обычный порядок байтов</param>
	proc
	Назначить_Локальный_Адрес_И_Порт
	(
		Описатель_Сокета Описатель_Сокета,
		readonly uint32 Адрес,
		readonly uint16 Порт
	);




	/// <summary>
	/// Помещает сокет в состояние прослушивания (ожидания входящих соединений)
	/// </summary>
	proc
	Прослушивать
	(
		Описатель_Сокета Описатель_Сокета,
		readonly uint32 Максимальная_Длина_Очереди_Входящих_Подключений
	);




	/* Address and port - network byte order, everywhere */

	/* Following functions are for IPv4 only */

	// address и port должны передаваться в сетевом порядке
	bool socket_bind(Описатель_Сокета socket, readonly uint32 address, readonly uint16 port);

	bool socket_listen(Описатель_Сокета socket, readonly uint32 back_log);

	// Возвращает описатель сокета или null в случае ошибки
	Описатель_Сокета socket_accept(Описатель_Сокета socket);

	bool socket_disconnect(Описатель_Сокета socket);

	// TCP send
	bool socket_send(Описатель_Сокета socket, readonly byte * data, readonly uint32 Length);

	// TCP receive
	// Length - на входе длина буфера, на выходе - количество полученных байт
	bool socket_receive(Описатель_Сокета socket, byte * buffer, uint32 * Length);

	// Получает локальный адрес и порт
	// Только IPv4
	proc socket_get_local_address_and_port(Описатель_Сокета socket, uint32 * Адрес, uint16 * Порт);

	// Получает удалённый адрес и порт соединённого сокета
	// Только IPv4
	proc socket_get_remote_address_and_port(Описатель_Сокета socket, uint32 * Адрес, uint16 * Порт);

	bool socket_send_to(Описатель_Сокета socket, readonly uint32 address, readonly uint16 port, readonly byte * datagram, readonly uint32 Length);
	bool socket_receive_from(Описатель_Сокета socket, uint32 * address, uint16 * port, byte * datagram, uint32 * Length);

	bool string_to_address(readonly char * string, uint32 * address);
	bool address_to_string(readonly uint32 address, char * string, readonly uint string_buffer_length);
	bool string_to_port(readonly char * string, uint16 * port);
	bool port_to_string(readonly uint16 port, char * string, readonly uint string_buffer_length);

	bool string_to_address(readonly wchar_t * string, uint32 * address);
	bool address_to_string(readonly uint32 address, wchar_t * string, readonly uint string_buffer_length);
	bool string_to_port(readonly wchar_t * string, uint16 * port);
	bool port_to_string(readonly uint16 port, wchar_t * string, readonly uint string_buffer_length);




	bool sockets_initialize();

	bool sockets_release();
}
