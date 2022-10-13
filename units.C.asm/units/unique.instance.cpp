#include "..\errors\errors.h"
#include "..\executable\executable.h"
#include "..\memory\memory.h"
#include "unique.instance.h"

namespace Windows {
	#include "..\common\targetver.h"
	#include <windows.h>
}




static HANDLE Описатель_Файла = null;




bool
unique_instance_acquire(const wchar_t * Unique_Instance_Guid)
{
	// dwFlagsAndAttributes
	// 
	// FILE_ATTRIBUTE_HIDDEN
	// FILE_FLAG_DELETE_ON_CLOSE

	HANDLE CreateFileW(
		[in]           LPCWSTR               lpFileName,
		[in]           DWORD                 dwDesiredAccess,
		[in]           DWORD                 dwShareMode,
		[in, optional] LPSECURITY_ATTRIBUTES lpSecurityAttributes,
		[in]           DWORD                 dwCreationDisposition,
		[in]           DWORD                 dwFlagsAndAttributes,
		[in, optional] HANDLE                hTemplateFile
	);
}
