namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include "Настройки.h"




namespace Настройки
{
	uint32
	Прочитать_Uint32
	(
		readonly uni_16_le * readonly Папка,
		readonly uni_16_le * readonly Имя_Значения
	)
	{

	}
}
