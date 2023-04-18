#pragma once




#include ".\sockets.h"




namespace Канал_Сообщений
{
    void Отправить(socket_handle Сокет, const byte* Сообщение, const int32 Длина);

    /// <summary>
    /// Длина - длина буфера в байтах.
    /// Таймаут - таймаут в миллисекундах.
    /// Возвращает длину полученного Сообщения в байтах.
    /// </summary>
    int32 Получить(socket_handle Сокет, byte* Буфер, int32 Длина);

    /// <summary>
    /// Отправляет int32 через Канал Сообщений
    /// </summary>
    void Отправить_Int32(socket_handle Сокет, const int32 Значение);

    /// <summary>
    /// Получает int32 через Канал Сообщений и возвращает это значение
    /// </summary>
    int32 Получить_Int32(socket_handle Сокет);
}
