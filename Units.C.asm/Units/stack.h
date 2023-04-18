#pragma once




#include ".\Generic.h"




/*	Experience of using malloc() and free():

	Calls to malloc() and free() are really expensive.

	At first, because of big count of allocated memory blocks (search of block is performed in each call).
	rsa_generate(2048) used near the 2.8 millions of calls to malloc(), near the 20 thousands of simultaneously
	allocated blocks, and near the 41% of processing time that was spent for these calls.

	At second, it has to be critical_section guarding common heap, and - on a server, in multithreading - it will give
	additional waitings that will decrease performance even more.

	That's why, we have to minimize these calls:
*/

/*	Memory stack for fast memory allocation.

	It is created once before some expensive function, is passed to function call and repassed by it to subsequent calls.
*/

/* Define this if you need stack profiling */
//#define STACK_PROFILING

typedef struct {
	/* Memory frame allocated for stack */
	byte * frame;
	/* Length of frame in bytes */
	uint64 Length;
	/* Current offset to unused memory */
	uint64 current;

	#if defined(STACK_PROFILING)
	/* Maximum using of stack memory */
	uint64 maximum;
	#endif
} stack_structure;

stack_structure * stack_create(const uint64 Length);
proc stack_free(stack_structure * stack);

byte * stack_allocate(stack_structure * stack, const uint64 Length);

/*	On function begin you have to save current position of stack in local variable.
	And before function exit you have to restore it - to free memory allocated during function work.
	If function does not allocate - only repass - it is not necessary.
*/
uint64 stack_reserve(stack_structure * stack);
proc stack_restore(stack_structure * stack, const uint64 reserve);
