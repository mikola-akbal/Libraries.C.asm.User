namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif
}




#include ".\Generic.h"
#include ".\critical.sections.h"




proc
critical_section_initialize(critical_section_body * critical_section, const uint32 spin_count){
	Framework::InitializeCriticalSection((Framework::LPCRITICAL_SECTION)critical_section);
	Framework::SetCriticalSectionSpinCount((Framework::LPCRITICAL_SECTION)critical_section, spin_count);
}

proc
critical_section_release(critical_section_body * critical_section){
	Framework::DeleteCriticalSection((Framework::LPCRITICAL_SECTION)critical_section);
}

proc
critical_section_lock(critical_section_body * critical_section){
	Framework::EnterCriticalSection((Framework::LPCRITICAL_SECTION)critical_section);
}

proc
critical_section_unlock(critical_section_body * critical_section){
	Framework::LeaveCriticalSection((Framework::LPCRITICAL_SECTION)critical_section);
}
