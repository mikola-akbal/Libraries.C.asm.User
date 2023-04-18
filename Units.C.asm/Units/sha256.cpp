namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif




	#ifndef Bcrypt_H

		#define Bcrypt_H

		#include <bcrypt.h>

		#pragma comment(lib, "Bcrypt.lib")

	#endif
}




#include ".\Generic.h"
#include ".\errors.h"
#include ".\sha256.h"
#include ".\exception.h"




proc sha256_hash(byte * Сообщение, const uint32 Длина, byte * Хэш){

	Framework::BCRYPT_ALG_HANDLE Описатель_Криптографического_Алгоритма = null;

	Framework::NTSTATUS Результат = Framework::BCryptOpenAlgorithmProvider(
		&Описатель_Криптографического_Алгоритма, // [out] BCRYPT_ALG_HANDLE * phAlgorithm,
		L"SHA256",                               // [in] LPCWSTR pszAlgId,
		null,                                    // [in] LPCWSTR pszImplementation,
		0                                        // [in] ULONG dwFlags
	);

	if (Результат != 0) // #define STATUS_SUCCESS ((NTSTATUS)0x00000000L)
	{
		error_uint64(L"BCryptOpenAlgorithmProvider() - Результат != STATUS_SUCCESS. Результат = ", Результат);

		throw new exception(L"Результат != STATUS_SUCCESS");
	}




	Результат = Framework::BCryptHash(
		Описатель_Криптографического_Алгоритма, // BCRYPT_ALG_HANDLE hAlgorithm,
		null,                                   // PUCHAR pbSecret,
		0,                                      // ULONG cbSecret,
		Сообщение,                              // PUCHAR pbInput,
		Длина,                                  // ULONG cbInput,
		Хэш,                                    // PUCHAR pbOutput,
		32                                      // ULONG cbOutput
	);




	Framework::BCryptCloseAlgorithmProvider(
		Описатель_Криптографического_Алгоритма, // [in, out] BCRYPT_ALG_HANDLE hAlgorithm,
		0                                       // [in] ULONG dwFlags
	);




	if (Результат != 0) // #define STATUS_SUCCESS ((NTSTATUS)0x00000000L)
	{
		error_uint64(L"BCryptHash() - Результат != STATUS_SUCCESS. Результат = ", Результат);

		throw new exception(L"Результат != STATUS_SUCCESS");
	}
}
