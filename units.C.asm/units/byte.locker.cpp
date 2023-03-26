#include "generic.h"

#include "byte.locker.h"




proc
byte_locker_initialize(byte * byte)
{
	*byte = byte_locker_marker_free;
}
