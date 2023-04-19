#include <string.h>

#include ".\errors.h"
#include ".\memory.h"
#include ".\stack.h"

stack_structure *
stack_create(const uint64 Length){
	uint64 common_length = sizeof(stack_structure) + Length;

	byte * common = memory_allocate((uint)common_length);
	if(!common){
		error_uint64("stack_create() - error in memory_allocate(). common_length = ", common_length);
		return null;
	}

	stack_structure * result = (stack_structure *)common;
	result->frame = common + sizeof(stack_structure);
	result->Length = Length;
	result->current = 0;

	#if defined(STACK_PROFILING)
	result->maximum = 0;
	#endif

	return result;
}




proc
stack_free(stack_structure * stack)
{
	if(stack == null) return;

	memory_free
	(
		stack,		// generic * address
		true		// const bool erase
					// bool executing_of_error
	);
}




byte *
stack_allocate(stack_structure * stack, const uint64 Length){
	if(stack->current + Length > stack->Length){
		error("stack_allocate() - stack->current + Length > stack->Length");
		error_uint64("stack_allocate() - stack->current = ", stack->current);
		error_uint64("stack_allocate() -         Length = ", Length);
		error_uint64("stack_allocate() -  stack->Length = ", stack->Length);
		return null;
	}

	byte * result = stack->frame + stack->current;
	stack->current += Length;

	#if defined(STACK_PROFILING)
	if(stack->current > stack->maximum) stack->maximum = stack->current;
	#endif

	return result;
}

uint64
stack_reserve(stack_structure * stack){
	return stack->current;
}

proc
stack_restore(stack_structure * stack, const uint64 reserve){
	stack->current = reserve;
}
