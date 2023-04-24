#pragma once




#include "Generic.h"
#include "Исключение.h"




/// <summary>
/// Сокет
/// </summary>
class Сокет
{
	/// <summary>
	/// Исключение сокета
	/// </summary>
	public:
	class
	Исключение_Сокета : public Исключение
	{
		public: Исключение_Сокета() : Исключение()
		{
			Имя_Типа = L"Исключение_Сокета";
		}
	};




	/// <summary>
	/// Семья сокета
	/// </summary>
	public:
	static
	class
	Семья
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
		public:
		static
		readonly
		int32
		IPv4 = 2;




		/// <summary>
		/// IPv6 - протокол Интернет, версия 6
		/// </summary>
		/// 
		/// <remarks>
		/// ws2def.h:
		/// 
		/// #define AF_INET6 23
		/// </remarks>
		public:
		static
		readonly
		int32
		IPv6 = 23;
	};




	/// <summary>
	/// Семья сокета
	/// </summary>
	private:
	int32
	семья;




	/// <summary>
	/// Тип сокета
	/// </summary>
	public:
	static
	class
	Тип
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
		public:
		static
		readonly
		int32
		Поток = 1;




		/// <summary>
		/// Датаграммный тип сокета
		/// </summary>
		/// 
		/// <remarks>
		/// WinSock2.h:
		/// 
		/// #define SOCK_DGRAM 2
		/// </remarks>
		public:
		static
		readonly
		int32
		Датаграмма = 2;
	};




	/// <summary>
	/// Тип сокета
	/// </summary>
	private:
	int32
	тип;




	/// <summary>
	/// Протокол сокета
	/// </summary>
	public:
	static
	class
	Протокол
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
		public:
		static
		readonly
		int32
		TCP = 6;




		/// <summary>
		/// TCP
		/// </summary>
		/// 
		/// <remarks>
		/// ws2def.h:
		/// 
		/// enum IPPROTO::IPPROTO_UDP = 17
		/// </remarks>
		public:
		static
		readonly
		int32
		UDP = 17;
	};




	/// <summary>
	/// Протокол сокета
	/// </summary>
	private:
	int32
	протокол;




	/// <summary>
	/// Недействительный описатель сокета
	/// </summary>
	/// 
	/// <remarks>
	/// То же, что INVALID_SOCKET
	/// </remarks>
	private: 
	static
	readonly
	uint
	Недействительный_Описатель = ((uint)(sint)(-1));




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
	/// </remarks>
	private:
	uint
	Описатель = Недействительный_Описатель;




	public:
	static
	generic *
	operator new(readonly uint Длина_В_Байтах);




	public:
	static
	proc
	operator delete(generic * readonly Указатель);




	/// <summary>
	/// Создаёт сокет с указанной семьёй, типом и протоколом.
	/// 
	/// В случае ошибки выбрасывает Исключение_Сокета.
	/// </summary>
	/// 
	/// <param name="Семья">Семья сокета</param>
	/// <param name="Тип">Тип сокета</param>
	/// <param name="Протокол">Протокол сокета</param>
	public:
	Сокет
	(
		readonly int32 Семья,
		readonly int32 Тип,
		readonly int32 Протокол
	);




	/// <summary>
	/// Пустой конструктор
	/// </summary>
	/// 
	/// <remarks>
	/// Не делает ничего, предназначен для внутреннего использования
	/// <remarks>
	private:
	Сокет();




	/// <summary>
	/// Недействительный конструктор.
	/// 
	/// Выбрасывает Исключение_Сокета.
	/// </summary>
	private:
	Сокет(readonly Сокет &);




	/// <summary>
	/// Закрывает сокет.
	/// 
	/// В случае ошибки выбрасывает Исключение_Сокета.
	/// </summary>
	public:
	proc
	Закрыть();




	/// <summary>
	/// Назначает сокету локальный адрес IPv4 и порт
	/// </summary>
	/// 
	/// <param name="Адрес">Адрес IPv4, обычный порядок байтов</param>
	/// <param name="Порт">Порт, обычный порядок байтов</param>
	public:
	proc
	Назначить_Локальный_Адрес_И_Порт
	(
		readonly uint32 Адрес,
		readonly uint16 Порт
	);




	public:
	proc
	Прослушивать_Входящие_Соединения
	(
		readonly uint32 Максимальная_Длина_Очереди_Входящих_Соединений
	);




	public:
	Сокет *
	Принять_Входящее_Соединение();
};




/// <summary>
/// Сокет
/// </summary>
namespace Сокет_Prev
{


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
