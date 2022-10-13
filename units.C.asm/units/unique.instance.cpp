#include "errors.h"
#include "executable.h"
#include "memory.h"
#include "unique.instance.h"

namespace Windows {
	#include "targetver.h"
	#include <windows.h>
}




static Windows::HANDLE Описатель_Файла = null;




bool
unique_instance_acquire(const wchar_t * Unique_Instance_Guid)
{
	// dwFlagsAndAttributes
	// 
	// FILE_ATTRIBUTE_HIDDEN
	// FILE_FLAG_DELETE_ON_CLOSE

	/*HANDLE CreateFileW(
		[in]           LPCWSTR               lpFileName,
		[in]           DWORD                 dwDesiredAccess,
		[in]           DWORD                 dwShareMode,
		[in, optional] LPSECURITY_ATTRIBUTES lpSecurityAttributes,
		[in]           DWORD                 dwCreationDisposition,
		[in]           DWORD                 dwFlagsAndAttributes,
		[in, optional] HANDLE                hTemplateFile
	);*/

	return true;
}
