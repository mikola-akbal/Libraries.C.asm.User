#include <string.h>
#include <stdio.h>
#include <stdlib.h>

namespace Windows
{
	#include "targetver.h"
	#include <windows.h>
}

#include "generic.h"
#include "errors.h"
#include "memory.h"
#include "strings.h"
#include "module.h"




// Длины буферов в символах

#define Длина_Буфера_Пути (4 * 1024)

#define Длина_Буфера_Папки Длина_Буфера_Пути

#define Длина_Буфера_Имени (512)

#define Длина_Буфера_Расширения Длина_Буфера_Имени

#define Длина_Буфера_Имени_Без_Расширения Длина_Буфера_Имени




static
module *
Общий_Экземпляр = null;




static
bool
Статическая_Переменная_Этого_Модуля;




module *
module_get(bool executing_of_error)
{
	if (Общий_Экземпляр != null)
	{
		return Общий_Экземпляр;
	}




	module * Экземпляр = null;

	Windows::HMODULE Описатель_Модуля = null;

	bool Результат = false;




	do
	{
		const uint64 Общая_Длина = sizeof(module)
								 + Длина_Буфера_Пути * sizeof(wchar_t)
								 + Длина_Буфера_Папки * sizeof(wchar_t)
								 + Длина_Буфера_Имени * sizeof(wchar_t)
								 + Длина_Буфера_Расширения * sizeof(wchar_t)
								 + Длина_Буфера_Имени_Без_Расширения * sizeof(wchar_t);




		byte * Общий_Блок_Памяти = memory_allocate(Общая_Длина, executing_of_error);

		if (Общий_Блок_Памяти == null)
		{
			if (executing_of_error == false)
			{
				error_uint64("module_get() - error in memory_allocate(). Общая_Длина = ", Общая_Длина);
			}

			break;
		}




		uint Смещение = 0;




		Экземпляр = (module *)(Общий_Блок_Памяти + Смещение);

		Смещение += sizeof(module);




		Экземпляр->path = (wchar_t *)(Общий_Блок_Памяти + Смещение);

		Смещение += Длина_Буфера_Пути * sizeof(wchar_t);




		Экземпляр->folder = (wchar_t *)(Общий_Блок_Памяти + Смещение);

		Смещение += Длина_Буфера_Папки * sizeof(wchar_t);




		Экземпляр->name = (wchar_t *)(Общий_Блок_Памяти + Смещение);

		Смещение += Длина_Буфера_Имени * sizeof(wchar_t);




		Экземпляр->extension = (wchar_t *)(Общий_Блок_Памяти + Смещение);

		Смещение += Длина_Буфера_Расширения * sizeof(wchar_t);




		Экземпляр->name_without_extension = (wchar_t *)(Общий_Блок_Памяти + Смещение);

		Смещение += Длина_Буфера_Имени_Без_Расширения * sizeof(wchar_t);




		Экземпляр->path[0] = 0;

		Экземпляр->folder[0] = 0;

		Экземпляр->name[0] = 0;

		Экземпляр->extension[0] = 0;

		Экземпляр->name_without_extension[0] = 0;




		Windows::BOOL Результат_BOOL = Windows::GetModuleHandleExW
		(
			GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,						// [in] DWORD dwFlags. The lpModuleName parameter is an address in the module.
			(Windows::LPCWSTR)&Статическая_Переменная_Этого_Модуля,		// [in, optional] LPCWSTR lpModuleName
			&Описатель_Модуля											// [out] HMODULE * phModule
		);

		if (!Результат_BOOL)
		{
			if (executing_of_error == false)
			{
				error_last();

				error("module_get() - error in Windows::GetModuleHandleExW()");
			}

			break;
		}




		uint32 Количество = Windows::GetModuleFileNameW
		(
			Описатель_Модуля,	// [in, optional] HMODULE hModule
			Экземпляр->path,	// [out] LPWSTR lpFilename
			Длина_Буфера_Пути	// [in] DWORD nSize
		);

		if (Количество == 0)
		{
			if (executing_of_error == false)
			{
				error_last();

				error("module_get() - error in Windows::GetModuleFileNameW()");
			}

			break;
		}




		// На всякий случай, финализируем строку нулём

		if (Количество >= Длина_Буфера_Пути)
		{
			Количество = Длина_Буфера_Пути - 1;
		}

		Экземпляр->path[Количество] = 0;




		// Копируем путь в папку

		if (!wchar_t_append(Экземпляр->folder, Длина_Буфера_Папки, Экземпляр->path, executing_of_error))
		{
			if (executing_of_error == false)
			{
				error("module_get() - error in wchar_t_append() - 1");
			}

			break;
		}




		int32 Индекс = (int32)Количество;

		while (--Индекс >= 0)
		{
			if (Экземпляр->folder[Индекс] == '\\')
			{
				break;
			}
		}

		if (Индекс < 0)
		{
			if (executing_of_error == false)
			{
				error(L"module_get() - strange: it is not possible to find \"\\\" in the path returned by Windows::GetModuleFileNameW() = \"", Экземпляр->folder, L"\"");
			}

			break;
		}




		// Copy name of module

		if (!wchar_t_append(Экземпляр->name, Длина_Буфера_Имени, Экземпляр->folder + Индекс + 1, executing_of_error))
		{
			if (executing_of_error == false)
			{
				error("module_get() - error in wchar_t_append() - 2");
			}

			break;
		}




		// End folder after slash

		Экземпляр->folder[Индекс + 1] = 0;

		if (!wchar_t_append(Экземпляр->name_without_extension, Длина_Буфера_Имени_Без_Расширения, Экземпляр->name, executing_of_error))
		{
			if (executing_of_error == false)
			{
				error("module_get() - error in wchar_t_append() - 3");
			}

			break;
		}




		// Ищем последнюю точку в имени файла
		wchar_t * Указатель_На_Последнюю_Точку = wcsrchr(Экземпляр->name_without_extension, L'.');

		// Если точка в имени файла присутствует
		if (Указатель_На_Последнюю_Точку != null)
		{
			if (!wchar_t_append(Экземпляр->extension, Длина_Буфера_Расширения, Указатель_На_Последнюю_Точку, executing_of_error))
			{
				if (executing_of_error == false)
				{
					error("module_get() - error in wchar_t_append() - 4");
				}

				break;
			}

			*Указатель_На_Последнюю_Точку = 0;
		}




		Общий_Экземпляр = Экземпляр;

		Результат = true;

	} while(false);




	if (Описатель_Модуля != null)
	{
		if (!Windows::FreeLibrary(Описатель_Модуля))
		{
			if (executing_of_error == false)
			{
				error_last();

				error("module_get() - error in Windows::FreeLibrary()");
			}
		}
	}




	if (Результат == false)
	{
		if (Экземпляр != null)
		{
			memory_free
			(
				Экземпляр,				// generic * address
				false,					// const bool erase
				executing_of_error		// bool executing_of_error
			);
		}

		return null;
	}




	return Общий_Экземпляр;
}
