#pragma once

#include "generic.h"

/* Atomic increment, returns initial value of variable */
extern "C" uint32 atomic_32_increment(uint32 * variable);
