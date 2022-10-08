#pragma once

#include "..\big.numbers\big.numbers.h"
#include "..\stack\stack.h"

bool prime_numbers_initialize(const uint64 reciprocal_length);
proc prime_numbers_release();

/* reach nearest prime number */
bool prime_number_reach(unsigned_big_number * number, stack_structure * stack);

/* Define this if you want to use debug routine for this module */
//#define PRIME_NUMBERS_DEBUG

#if defined(PRIME_NUMBERS_DEBUG)
	bool prime_number_is_prime_by_trial_division(const uint64 number);
#endif
