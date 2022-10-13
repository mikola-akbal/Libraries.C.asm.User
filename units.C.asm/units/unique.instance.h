#include "..\..\common\generic.h"

//TODO: утерянный код

proc unique_instance_initialize();

proc unique_instance_release();

bool unique_instance_acquire(const wchar_t * Unique_Instance_Guid, bool Параметр);

bool unique_instance_in_logon_session_acquire(const wchar_t * Unique_Instance_Guid);
