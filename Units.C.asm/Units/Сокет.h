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
	/// Исключение, выбрасываемое в случае закрытия соединения
	/// </summary>
	public:
	class
	Соединение_Закрыто : public Исключение_Сокета
	{
		public: Соединение_Закрыто() : Исключение_Сокета()
		{
			Имя_Типа = L"Соединение_Закрыто";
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




	/// <summary>
	/// Помещает сокет в состояние прослушивания входящих соединений
	/// </summary>
	public:
	proc
	Прослушивать_Входящие_Соединения
	(
		readonly uint32 Максимальная_Длина_Очереди_Входящих_Соединений
	);




	/// <summary>
	/// Принимает входящее соединение
	/// </summary>
	public:
	Сокет *
	Принять_Входящее_Соединение();




	/// <summary>
	/// Отсоединяет соединённый сокет
	/// </summary>
	public:
	proc
	Отсоединить();




	/// <summary>
	/// Отправляет данные в соединённый сокет
	/// </summary>
	/// 
	/// <param name="Буфер">Указатель на буфер с данными</param>
	/// <param name="Длина">Длина данных в байтах</param>
	public:
	proc
	Отправить
	(
		readonly byte * readonly Буфер,
		readonly uint32 Длина
	);




	/// <summary>
	/// Принимает данные из соединённого сокета
	/// </summary>
	/// 
	/// <param name="Буфер">Буфер, в который записываются принимаемые данные</param>
	/// <param name="Длина">Длина буфера в байтах</param>
	/// 
	/// <returns>
	/// Количество принятых байт
	/// </returns>
	public:
	uint32
	Принять
	(
		byte * readonly Буфер,
		readonly uint32 Длина
	);




	/// <summary>
	/// Отправляет указанному адресу IPv4 и порту датаграмму
	/// </summary>
	/// 
	/// <param name="Адрес">Адрес IPv4, обычный порядок байтов</param>
	/// <param name="Порт">Порт, обычный порядок байтов</param>
	/// <param name="Датаграмма">Указатель на буфер, содержащий датаграмму</param>
	/// <param name="Длина">Длина датаграммы в байтах</param>
	public:
	proc
	Отправить
	(
		readonly uint32 Адрес,
		readonly uint16 Порт,
		readonly byte * readonly Датаграмма,
		readonly uint32 Длина
	);
};




/// <summary>
/// Сокет
/// </summary>
namespace Сокет_Prev
{


	/* Address and port - network byte order, everywhere */

	/* Following functions are for IPv4 only */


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
