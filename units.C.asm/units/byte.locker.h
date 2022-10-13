#pragma once

#include "generic.h"

/*	Byte locker here means simple byte in memory with possible values 0 and 1.
	It is locked by atomic instruction "(LOCK)XCHG byte ptr [semaphore], al(=1)".
	"byte_lock" repeats this instruction infinitely until receives value of byte == 0.

	It is good for fast atomic operations - when locking cycle is cheaper then putting thread
	into the waiting state.
*/

proc byte_locker_initialize(byte * byte);

extern "C" proc byte_lock(byte * byte);
extern "C" proc byte_unlock(byte * byte);
