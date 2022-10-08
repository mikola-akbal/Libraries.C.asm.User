#pragma once

#include "..\..\common\generic.h"

/*	Semaphore here means simple byte in memory with possible values 0 and 1.
	It is locked by atomic instruction "(LOCK)XCHG byte ptr [semaphore], al(=1)".
	"semaphore_lock" repeats this instruction infinitely until receives value of semaphore == 0.

	It is good for fast atomic operations - when locking cycle is cheaper then putting thread
	into the waiting state.
*/

proc semaphore_initialize(byte * semaphore);

extern "C" proc semaphore_lock(byte * semaphore);
extern "C" proc semaphore_unlock(byte * semaphore);
