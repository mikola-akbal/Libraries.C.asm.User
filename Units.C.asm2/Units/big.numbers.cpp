#include <string.h>
#include <stdlib.h>

#include "errors.h"
#include "files.h"
#include "memory.h"
#include "stack.h"
#include "big.numbers.h"




/*********************************************************************************************************************************/
/************************************** BIG NUMBERS PERFORMANCE PROFILING ********************************************************/
/*********************************************************************************************************************************/

#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)

#include "..\time.stamp.counter\time.stamp.counter.h"

extern "C" uint64 big_numbers_performance_bit_length = 0;
extern "C" uint64 big_numbers_performance_lowest_zero_bits_length = 0;
extern "C" uint64 big_numbers_performance_increment = 0;
extern "C" uint64 big_numbers_performance_decrement = 0;
extern "C" uint64 big_numbers_performance_zero_unsigned = 0;
extern "C" uint64 big_numbers_performance_multiplicate_simple = 0;
extern "C" uint64 big_numbers_performance_square = 0;
extern "C" uint64 big_numbers_performance_add_to_offset = 0;
extern "C" uint64 big_numbers_performance_subtract = 0;
extern "C" uint64 big_numbers_performance_shift_right = 0;
extern "C" uint64 big_numbers_performance_shift_left = 0;
extern "C" uint64 big_numbers_performance_compare = 0;
extern "C" uint64 big_numbers_performance_squeeze_length = 0;

uint64 big_numbers_performance_create_unsigned = 0;
uint64 big_numbers_performance_create_signed = 0;
uint64 big_numbers_performance_create_real = 0;

uint64 big_numbers_performance_free = 0;

uint64 big_numbers_performance_create_unsigned_stack = 0;
uint64 big_numbers_performance_create_signed_stack = 0;
uint64 big_numbers_performance_create_real_stack = 0;

uint64 big_numbers_performance_copy_unsigned = 0;
uint64 big_numbers_performance_copy_signed = 0;
uint64 big_numbers_performance_copy_real = 0;

uint64 big_numbers_performance_zero_signed = 0;
uint64 big_numbers_performance_zero_real = 0;

uint64 big_numbers_performance_set_unsigned = 0;
uint64 big_numbers_performance_set_signed = 0;
uint64 big_numbers_performance_set_real = 0;

uint64 big_numbers_performance_add_unsigned = 0;
uint64 big_numbers_performance_add_signed = 0;
uint64 big_numbers_performance_add_real = 0;

uint64 big_numbers_performance_multiplicate_unsigned = 0;
uint64 big_numbers_performance_multiplicate_signed = 0;
uint64 big_numbers_performance_multiplicate_real = 0;

uint64 big_numbers_performance_reciprocal = 0;

uint64 big_numbers_performance_power_by_modulus_reciprocal = 0;
uint64 big_numbers_performance_power_by_modulus = 0;

uint64 big_numbers_performance_divide_reciprocal = 0;
uint64 big_numbers_performance_divide = 0;

uint64 big_numbers_performance_extended_euclid = 0;
uint64 big_numbers_performance_floor = 0;
uint64 big_numbers_performance_squeeze_precision = 0;

uint64 big_numbers_performance_bit_value = 0;

proc
big_numbers_performance_initialize(){
	big_numbers_performance_bit_length = 0;
	big_numbers_performance_lowest_zero_bits_length = 0;
	big_numbers_performance_increment = 0;
	big_numbers_performance_decrement = 0;
	big_numbers_performance_zero_unsigned = 0;
	big_numbers_performance_multiplicate_simple = 0;
	big_numbers_performance_square = 0;
	big_numbers_performance_add_to_offset = 0;
	big_numbers_performance_subtract = 0;
	big_numbers_performance_shift_right = 0;
	big_numbers_performance_shift_left = 0;
	big_numbers_performance_compare = 0;
	big_numbers_performance_squeeze_length = 0;

	big_numbers_performance_create_unsigned = 0;
	big_numbers_performance_create_signed = 0;
	big_numbers_performance_create_real = 0;

	big_numbers_performance_free = 0;

	big_numbers_performance_create_unsigned_stack = 0;
	big_numbers_performance_create_signed_stack = 0;
	big_numbers_performance_create_real_stack = 0;

	big_numbers_performance_copy_unsigned = 0;
	big_numbers_performance_copy_signed = 0;
	big_numbers_performance_copy_real = 0;

	big_numbers_performance_zero_signed = 0;
	big_numbers_performance_zero_real = 0;

	big_numbers_performance_set_unsigned = 0;
	big_numbers_performance_set_signed = 0;
	big_numbers_performance_set_real = 0;

	big_numbers_performance_add_unsigned = 0;
	big_numbers_performance_add_signed = 0;
	big_numbers_performance_add_real = 0;

	big_numbers_performance_multiplicate_unsigned = 0;
	big_numbers_performance_multiplicate_signed = 0;
	big_numbers_performance_multiplicate_real = 0;

	big_numbers_performance_reciprocal = 0;

	big_numbers_performance_power_by_modulus_reciprocal = 0;
	big_numbers_performance_power_by_modulus = 0;

	big_numbers_performance_divide_reciprocal = 0;
	big_numbers_performance_divide = 0;

	big_numbers_performance_extended_euclid = 0;
	big_numbers_performance_floor = 0;
	big_numbers_performance_squeeze_precision = 0;

	big_numbers_performance_bit_value = 0;
}




proc
big_numbers_performance_print(const uint64 total){
	error("");
	error("**********************************************************************************************");
	error("************* BIG NUMBERS PERFORMANCE PROFILING **********************************************");
	error("**********************************************************************************************");
	error("");

	error_uint64("total = ", total);

	if(total){
		error("");
		error("performances / total :");
		error("");

		error_real64("big_number_bit_length()                   = ", (real64)big_numbers_performance_bit_length / (real64)total);
		error_real64("big_number_lowest_zero_bits_length()      = ", (real64)big_numbers_performance_lowest_zero_bits_length / (real64)total);
		error_real64("big_number_increment()                    = ", (real64)big_numbers_performance_increment / (real64)total);
		error_real64("big_number_decrement()                    = ", (real64)big_numbers_performance_decrement / (real64)total);
		error_real64("big_number_zero(unsigned)                 = ", (real64)big_numbers_performance_zero_unsigned / (real64)total);
		error_real64("big_number_multiplicate_simple            = ", (real64)big_numbers_performance_multiplicate_simple / (real64)total);
		error_real64("big_number_square()                       = ", (real64)big_numbers_performance_square / (real64)total);
		error_real64("big_number_add(unsigned)                  = ", (real64)big_numbers_performance_add_unsigned / (real64)total);
		error_real64("big_number_add_to_offset()                = ", (real64)big_numbers_performance_add_to_offset / (real64)total);
		error_real64("big_number_subtract()                     = ", (real64)big_numbers_performance_subtract / (real64)total);
		error_real64("big_number_shift_right()                  = ", (real64)big_numbers_performance_shift_right / (real64)total);
		error_real64("big_number_shift_left()                   = ", (real64)big_numbers_performance_shift_left / (real64)total);
		error_real64("big_number_compare()                      = ", (real64)big_numbers_performance_compare / (real64)total);
		error_real64("big_number_squeeze_length()               = ", (real64)big_numbers_performance_squeeze_length / (real64)total);
		error("");
		error_real64("big_number_create_unsigned()              = ", (real64)big_numbers_performance_create_unsigned / (real64)total);
		error_real64("big_number_create_signed()                = ", (real64)big_numbers_performance_create_signed / (real64)total);
		error_real64("big_number_create_real()                  = ", (real64)big_numbers_performance_create_real / (real64)total);
		error("");
		error_real64("big_number_free()                         = ", (real64)big_numbers_performance_free / (real64)total);
		error("");
		error_real64("big_number_create_unsigned(stack)         = ", (real64)big_numbers_performance_create_unsigned_stack / (real64)total);
		error_real64("big_number_create_signed(stack)           = ", (real64)big_numbers_performance_create_signed_stack / (real64)total);
		error_real64("big_number_create_real(stack)             = ", (real64)big_numbers_performance_create_real_stack / (real64)total);
		error("");
		error_real64("big_number_copy(unsigned)                 = ", (real64)big_numbers_performance_copy_unsigned / (real64)total);
		error_real64("big_number_copy(signed)                   = ", (real64)big_numbers_performance_copy_signed / (real64)total);
		error_real64("big_number_copy(real)                     = ", (real64)big_numbers_performance_copy_real / (real64)total);
		error("");
		error_real64("big_number_zero(signed)                   = ", (real64)big_numbers_performance_zero_signed / (real64)total);
		error_real64("big_number_zero(real)                     = ", (real64)big_numbers_performance_zero_real / (real64)total);
		error("");
		error_real64("big_number_set(unsigned)                  = ", (real64)big_numbers_performance_set_unsigned / (real64)total);
		error_real64("big_number_set(signed)                    = ", (real64)big_numbers_performance_set_signed / (real64)total);
		error_real64("big_number_set(real)                      = ", (real64)big_numbers_performance_set_real / (real64)total);
		error("");
		error_real64("big_number_add(signed)                    = ", (real64)big_numbers_performance_add_signed / (real64)total);
		error_real64("big_number_add(real)                      = ", (real64)big_numbers_performance_add_real / (real64)total);
		error("");
		error_real64("big_number_multiplicate(unsigned)         = ", (real64)big_numbers_performance_multiplicate_unsigned / (real64)total);
		error_real64("big_number_multiplicate(signed)           = ", (real64)big_numbers_performance_multiplicate_signed / (real64)total);
		error_real64("big_number_multiplicate(real)             = ", (real64)big_numbers_performance_multiplicate_real / (real64)total);
		error("");
		error_real64("big_number_reciprocal()                   = ", (real64)big_numbers_performance_reciprocal / (real64)total);
		error("");
		error_real64("big_number_power_by_modulus(reciprocal)   = ", (real64)big_numbers_performance_power_by_modulus_reciprocal / (real64)total);
		error_real64("big_number_power_by_modulus()             = ", (real64)big_numbers_performance_power_by_modulus / (real64)total);
		error("");
		error_real64("big_number_divide(reciprocal)             = ", (real64)big_numbers_performance_divide_reciprocal / (real64)total);
		error_real64("big_number_divide()                       = ", (real64)big_numbers_performance_divide / (real64)total);
		error("");
		error_real64("big_number_extended_euclid()              = ", (real64)big_numbers_performance_extended_euclid / (real64)total);
		error_real64("big_number_floor()                        = ", (real64)big_numbers_performance_floor / (real64)total);
		error_real64("big_number_squeeze_precision()            = ", (real64)big_numbers_performance_squeeze_precision / (real64)total);
		error("");
		error_real64("big_number_bit_value()                    = ", (real64)big_numbers_performance_bit_value / (real64)total);
	}
}

#endif

/*********************************************************************************************************************************/
/************************************* BIG NUMBERS PERFORMANCE PROFILING - END ***************************************************/
/*********************************************************************************************************************************/




unsigned_big_number *
big_number_create_unsigned(const uint64 buffer_length)
{
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	if(buffer_length == 0){
		error("big_number_create_unsigned(0) - buffer can not have zero length");
		return null;
	}

	uint64 length = sizeof(unsigned_big_number) + buffer_length * sizeof(uint64);

	byte * common = memory_allocate((uint)length);
	if(!common){
		error_uint64("big_number_create_unsigned() - error in memory_allocate(). length = ", length);
		return null;
	}

	unsigned_big_number * result = (unsigned_big_number *)common;

	result->buffer = (uint64 *)(common + sizeof(unsigned_big_number));
	result->buffer_length = buffer_length;
	result->length = buffer_length;

	/* Create it uninitialized */
	result->buffer[buffer_length - 1] = 0x756E696E; /* "unin" */

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_create_unsigned += time_stamp_counter() - performance_begin;
	#endif

	return result;
}




signed_big_number *
big_number_create_signed(const uint64 buffer_length)
{
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	if(buffer_length == 0){
		error("big_number_create_signed(0) - buffer can not have zero length");
		return null;
	}

	uint64 length = sizeof(signed_big_number) + sizeof(unsigned_big_number) + buffer_length * sizeof(uint64);

	byte * common = memory_allocate((uint)length);
	if(!common){
		error_uint64("big_number_create_signed() - error in memory_allocate(). length = ", length);
		return null;
	}

	signed_big_number * result = (signed_big_number *)common;

	result->value = (unsigned_big_number *)(common + sizeof(signed_big_number));
	result->sign = (+1);

	result->value->buffer = (uint64 *)(common + sizeof(signed_big_number) + sizeof(unsigned_big_number));
	result->value->buffer_length = buffer_length;
	result->value->length = buffer_length;

	/* Create it uninitialized */
	result->value->buffer[buffer_length - 1] = 0x756E696E; /* "unin" */

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_create_signed += time_stamp_counter() - performance_begin;
	#endif

	return result;
}




real_big_number *
big_number_create_real(const uint64 buffer_length)
{
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	if(buffer_length == 0){
		error("big_number_create_real(0) - buffer can not have zero length");
		return null;
	}

	uint64 length = sizeof(real_big_number) + sizeof(unsigned_big_number) + buffer_length * sizeof(uint64);

	byte * common = memory_allocate((uint)length);
	if(!common){
		error_uint64("big_number_create_real() - error in memory_allocate(). length = ", length);
		return null;
	}

	real_big_number * result = (real_big_number *)common;

	result->mantissa = (unsigned_big_number *)(common + sizeof(real_big_number));
	result->sign = (+1);
	result->exponent = 0;

	result->mantissa->buffer = (uint64 *)(common + sizeof(real_big_number) + sizeof(unsigned_big_number));
	result->mantissa->buffer_length = buffer_length;
	result->mantissa->length = buffer_length;

	/* Create it uninitialized */
	result->mantissa->buffer[buffer_length - 1] = 0x756E696E; /* "unin" */

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_create_real += time_stamp_counter() - performance_begin;
	#endif

	return result;
}




proc
big_number_free(generic * number)
{
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif




	memory_free
	(
		number,		// generic * address
		true		// const bool erase
					// bool executing_of_error
	);




	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_free += time_stamp_counter() - performance_begin;
	#endif
}




unsigned_big_number *
big_number_create_unsigned(stack_structure * stack, const uint64 buffer_length)
{
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	if(buffer_length == 0){
		error("big_number_create_unsigned(stack, 0) - buffer can not have zero length");
		return null;
	}

	uint64 length = sizeof(unsigned_big_number) + buffer_length * sizeof(uint64);

	byte * common = stack_allocate(stack, length);
	if(!common){
		error_uint64("big_number_create_unsigned(stack) - error in stack_allocate(). length = ", length);
		return null;
	}

	unsigned_big_number * result = (unsigned_big_number *)common;

	result->buffer = (uint64 *)(common + sizeof(unsigned_big_number));
	result->buffer_length = buffer_length;
	result->length = buffer_length;

	/* Create it uninitialized */
	result->buffer[buffer_length - 1] = 0x756E696E; /* "unin" */

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_create_unsigned_stack += time_stamp_counter() - performance_begin;
	#endif

	return result;
}




signed_big_number *
big_number_create_signed(stack_structure * stack, const uint64 buffer_length)
{
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	if(buffer_length == 0){
		error("big_number_create_signed(stack, 0) - buffer can not have zero length");
		return null;
	}

	uint64 length = sizeof(signed_big_number) + sizeof(unsigned_big_number) + buffer_length * sizeof(uint64);

	byte * common = stack_allocate(stack, length);
	if(!common){
		error_uint64("big_number_create_signed(stack) - error in stack_allocate(). length = ", length);
		return null;
	}

	signed_big_number * result = (signed_big_number *)common;

	result->value = (unsigned_big_number *)(common + sizeof(signed_big_number));
	result->sign = (+1);

	result->value->buffer = (uint64 *)(common + sizeof(signed_big_number) + sizeof(unsigned_big_number));
	result->value->buffer_length = buffer_length;
	result->value->length = buffer_length;

	/* Create it uninitialized */
	result->value->buffer[buffer_length - 1] = 0x756E696E; /* "unin" */

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_create_signed_stack += time_stamp_counter() - performance_begin;
	#endif

	return result;
}




real_big_number *
big_number_create_real(stack_structure * stack, const uint64 buffer_length)
{
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	if(buffer_length == 0){
		error("big_number_create_real(stack, 0) - buffer can not have zero length");
		return null;
	}

	uint64 length = sizeof(real_big_number) + sizeof(unsigned_big_number) + buffer_length * sizeof(uint64);

	byte * common = stack_allocate(stack, length);
	if(!common){
		error_uint64("big_number_create_real(stack) - error in stack_allocate(). length = ", length);
		return null;
	}

	real_big_number * result = (real_big_number *)common;

	result->mantissa = (unsigned_big_number *)(common + sizeof(real_big_number));
	result->sign = (+1);
	result->exponent = 0;

	result->mantissa->buffer = (uint64 *)(common + sizeof(real_big_number) + sizeof(unsigned_big_number));
	result->mantissa->buffer_length = buffer_length;
	result->mantissa->length = buffer_length;

	/* Create it uninitialized */
	result->mantissa->buffer[buffer_length - 1] = 0x756E696E; /* "unin" */

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_create_real_stack += time_stamp_counter() - performance_begin;
	#endif

	return result;
}




bool
big_number_read(const wchar_t * path, unsigned_big_number * number)
{
	bool result = false;

	file_handle file = null;

	do {
		file = file_open(path, access_read, share_read);
		if(!file){
			error(L"big_number_read() - error in file_open(access_read). path = \"", path, L"\"");
			break;
		}

		uint64 length64;
		if(!file_get_length(file, &length64)){
			error("big_number_read() - error in file_get_length()");
			break;
		}

		uint32 length = (uint32)length64;

		if(length > number->buffer_length * sizeof(uint64)){
			error_uint64("big_number_read() - file length is bigger then buffer length. length = ", length);
			break;
		}

		if(!file_set_position(file, file_begin, 0)){
			error("big_number_read() - error in file_set_position()");
			break;
		}

		big_number_zero(number);

		uint32 bytes_read;
		if(!file_read(file, (byte *)number->buffer, length, &bytes_read)){
			error("big_number_read() - error in file_read()");
			break;
		}

		if(bytes_read != length){
			error("big_number_read() - bytes_read != length");
			break;
		}

		number->length = length / sizeof(uint64);
		if(length % sizeof(uint64)) number->length++;

		big_number_squeeze_length(number);

		result = true;
	} while(null);

	file_close(file);

	return result;
}




bool
big_number_write(const unsigned_big_number * number, const wchar_t * path)
{
	bool result = false;

	file_handle file = null;

	do {
		file = file_open(path, access_write, share_none);
		if(!file){
			error(L"big_number_write() - error in file_open(access_write). path = \"", path, L"\"");
			break;
		}

		if(!file_set_length(file, 0)){
			error("big_number_write() - error in file_set_length()");
			break;
		}

		if(!file_set_position(file, file_begin, 0)){
			error("big_number_write() - error in file_set_position()");
			break;
		}

		if(!file_write(file, (byte *)number->buffer, (uint32)number->length * sizeof(uint64))){
			error("big_number_write() - error in file_write()");
			break;
		}

		result = true;
	} while(null);

	file_close(file);

	return result;
}




bool
big_number_copy(const unsigned_big_number * from, unsigned_big_number * to)
{
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	if(from->length > to->buffer_length){
		error("big_number_copy() - from->length is greater than to->buffer_length");
		return false;
	}

	memcpy(to->buffer, from->buffer, (uint)from->length * sizeof(uint64));
	if(to->length > from->length) memset(to->buffer + from->length, 0, (uint)(to->length - from->length) * sizeof(uint64));
	to->length = from->length;

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_copy_unsigned += time_stamp_counter() - performance_begin;
	#endif

	return true;
}




bool
big_number_copy(const signed_big_number * from, signed_big_number * to)
{
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	if(!big_number_copy(from->value, to->value)) return false;
	to->sign = from->sign;

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_copy_signed += time_stamp_counter() - performance_begin;
	#endif

	return true;
}




bool
big_number_copy(const real_big_number * from, real_big_number * to)
{
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	if(!big_number_copy(from->mantissa, to->mantissa)) return false;
	to->sign = from->sign;
	to->exponent = from->exponent;

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_copy_real += time_stamp_counter() - performance_begin;
	#endif

	return true;
}




proc
big_number_zero(signed_big_number * number)
{
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	if(number->sign){
		big_number_zero(number->value);
		number->sign = (0);
	}

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_zero_signed += time_stamp_counter() - performance_begin;
	#endif
}




proc
big_number_zero(real_big_number * number)
{
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	if(number->sign){
		big_number_zero(number->mantissa);
		number->sign = (0);
		number->exponent = 0;
	}

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_zero_real += time_stamp_counter() - performance_begin;
	#endif
}




proc
big_number_set(unsigned_big_number * number, const uint64 value)
{
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	big_number_zero(number);
	number->buffer[0] = value;
	number->length = 1;
	big_number_squeeze_length(number);

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_set_unsigned += time_stamp_counter() - performance_begin;
	#endif
}




proc
big_number_set(signed_big_number * number, const int64 sign, const uint64 value)
{
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	if(sign && value){
		big_number_set(number->value, value);
		number->sign = sign;
	}
	else {
		big_number_zero(number);
	}

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_set_signed += time_stamp_counter() - performance_begin;
	#endif
}




proc
big_number_set(real_big_number * number, const int64 sign, const uint64 mantissa, const int64 exponent)
{
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	if(sign && mantissa){
		big_number_set(number->mantissa, mantissa);
		number->sign = sign;
		number->exponent = exponent;
	}
	else {
		big_number_zero(number);
	}

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_set_real += time_stamp_counter() - performance_begin;
	#endif
}




bool
big_number_is_zero(const unsigned_big_number * number)
{
	if(number->length == 0) return true;
	return false;
}




bool
big_number_is_zero(const signed_big_number * number)
{
	if(number->sign == 0) return true;
	return false;
}




bool
big_number_is_zero(const real_big_number * number)
{
	if(number->sign == 0) return true;
	return false;
}




bool
big_number_is_one(const unsigned_big_number * number)
{
	if(number->length == 1) if(number->buffer[0] == 1) return true;
	return false;
}




//**************************************************************************************************************************************************************************************************************************************
//************ SPECIAL REALIZATION *****************************************************************************************************************************************************************************************************
//**************************************************************************************************************************************************************************************************************************************

/* Microsoft Visual Studio x86-64 */
#if defined(_M_AMD64)
	/* Realization in assembler module */
#else

extern "C"
proc
big_number_zero(unsigned_big_number * number)
{
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	if(number->length){
		memset(number->buffer, 0, (uint)number->length * sizeof(uint64));
		number->length = 0;
	}

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_zero_unsigned += time_stamp_counter() - performance_begin;
	#endif
}




extern "C"
proc
big_number_squeeze_length(unsigned_big_number * number)
{
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	while(number->length){
		if(number->buffer[number->length - 1]) break;
		number->length--;
	}

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_squeeze_length += time_stamp_counter() - performance_begin;
	#endif
}




extern "C"
uint64
big_number_bit_length(const unsigned_big_number * number)
{
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	if(big_number_is_zero(number)) return 0;

	uint64 last = number->buffer[number->length - 1];
	uint32 shift_out = 0;
	while(last) { last >>= 1; shift_out++; }

	uint64 result = (number->length - 1) * sizeof(uint64) * 8 + shift_out;

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_bit_length += time_stamp_counter() - performance_begin;
	#endif

	return result;
}




extern "C"
uint64
big_number_lowest_zero_bits_length(const unsigned_big_number * number)
{
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	if(big_number_is_zero(number)) return 0;

	uint64 index;
	for(index = 0; index < number->length; index++) if(number->buffer[index]) break;

	uint64 non_zero = number->buffer[index];
	uint32 shift_out = 0;
	while(non_zero) { non_zero <<= 1; shift_out++; }

	uint64 result = (index + 1) * sizeof(uint64) * 8 - shift_out;

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_lowest_zero_bits_length += time_stamp_counter() - performance_begin;
	#endif

	return result;
}




extern "C"
bool
big_number_increment(unsigned_big_number * number)
{
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	uint64 index = 0;
	while(index < number->buffer_length){
		if(++number->buffer[index++]) break;
		if(index == number->buffer_length) { error("big_number_increment() - out of buffer"); return false; }
	}

	if(index > number->length) number->length = index;

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_increment += time_stamp_counter() - performance_begin;
	#endif

	return true;
}




extern "C"
bool
big_number_decrement(unsigned_big_number * number)
{
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	if(number->length == 0){
		error("big_number_decrement() - downflow");
		return false;
	}

	uint64 index = 0;
	while(true) if(--number->buffer[index++] != ~(uint64)(0)) break;

	big_number_squeeze_length(number);

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_decrement += time_stamp_counter() - performance_begin;
	#endif

	return true;
}




extern "C"
bool
big_number_add_to_offset(unsigned_big_number * number, const uint64 offset, const unsigned_big_number * add)
{
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	if(big_number_is_zero(add)) return true;

	if(number->buffer_length < offset + add->length){
		error("big_number_add_to_offset() - number->buffer_length < offset + add->length");
		return false;
	}

	uint64 highest_carry_index = 0;

	for(uint64 index = 0; index < add->length; index++){
		bool carry = false;

		if(number->buffer[offset + index] > ~(uint64)(0) - add->buffer[index]) carry = true;
		number->buffer[offset + index] += add->buffer[index];

		if(carry){
			uint64 carry_index = offset + index + 1;
			while(true){
				if(carry_index >= number->buffer_length){
					error("big_number_add_to_offset() - overflow");
					return false;
				}

				if(carry_index > highest_carry_index) highest_carry_index = carry_index;

				if(++number->buffer[carry_index++]) break;
			}
		}
	}

	uint64 length_of_changes;
	if(offset + add->length > highest_carry_index + 1) length_of_changes = offset + add->length;
	else length_of_changes = highest_carry_index + 1;

	if(length_of_changes > number->length){
		number->length = length_of_changes;
		big_number_squeeze_length(number);
	}

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_add_to_offset += time_stamp_counter() - performance_begin;
	#endif

	return true;
}




extern "C"
bool
big_number_subtract(unsigned_big_number * number, const unsigned_big_number * subtract)
{
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	if(big_number_is_zero(subtract)) return true;

	if(number->length < subtract->length){
		error("big_number_subtract() - number->length < subtract->length");
		return false;
	}

	for(uint64 index = 0; index < subtract->length; index++){
		bool borrow = false;

		if(number->buffer[index] < subtract->buffer[index]) borrow = true;
		number->buffer[index] -= subtract->buffer[index];

		if(borrow){
			uint64 borrow_index = index + 1;
			while(true){
				if(borrow_index >= number->length){
					error("big_number_subtract() - downflow");
					return false;
				}

				if(--number->buffer[borrow_index++] != ~(uint64)(0)) break;
			}
		}
	}

	big_number_squeeze_length(number);

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_subtract += time_stamp_counter() - performance_begin;
	#endif

	return true;
}




extern "C"
bool
big_number_multiplicate_simple(const unsigned_big_number * first, const unsigned_big_number * second, unsigned_big_number * result)
{
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	big_number_zero(result);

	if(big_number_is_zero(first) || big_number_is_zero(second)) return true;

	uint64 result_length = first->length + second->length;

	if(result_length > result->buffer_length){
		error("big_number_multiplicate() - result buffer is too small");
		return false;
	}

	result->length = result_length;

	/* Multiplication of two polynoms by half_integers */
	for(uint64 first_index = 0; first_index < first->length * 2; first_index++){
		uint64 first_segment = *((const uint32 *)first->buffer + first_index);

		for(uint64 second_index = 0; second_index < second->length * 2; second_index++){
			uint64 second_segment = *((const uint32 *)second->buffer + second_index);

			uint64 multiplication = first_segment * second_segment;
			/* 2 ^ (n + m) + offset */
			uint64 result_offset = (first_index + second_index) * sizeof(uint32);
			uint64 * unsigned_native_in_result = (uint64 *)((byte *)result->buffer + result_offset);

			bool overflow = false;
			if(multiplication > ~(uint64)(0) - *unsigned_native_in_result) overflow = true;
			*unsigned_native_in_result += multiplication;

			if(overflow){
				uint64 overflow_offset = result_offset + sizeof(uint64);
				while(true){
					if(++(*(uint32 *)((byte *)result->buffer + overflow_offset))) break;
					overflow_offset += sizeof(uint32);
				}
			}
		}
	}

	big_number_squeeze_length(result);

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_multiplicate_simple += time_stamp_counter() - performance_begin;
	#endif

	return true;
}

extern "C"
bool
big_number_square(const unsigned_big_number * number, unsigned_big_number * result){
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	big_number_zero(result);

	if(big_number_is_zero(number)) return true;

	uint64 result_length = number->length * 2;

	if(result_length > result->buffer_length){
		error("big_number_square() - result buffer is too small");
		return false;
	}

	result->length = result_length;

	for(uint64 first_index = 0; first_index < number->length * 2; first_index++){
		uint64 first_segment = *((const uint32 *)number->buffer + first_index);

		for(uint64 second_index = first_index; second_index < number->length * 2; second_index++){
			uint64 second_segment = *((const uint32 *)number->buffer + second_index);

			uint64 multiplication = first_segment * second_segment;
			/* 2 ^ (n + m) */
			uint64 result_offset = (first_index + second_index) * sizeof(uint32);
			uint64 * unsigned_native_in_result = (uint64 *)((byte *)result->buffer + result_offset);

			#define add_to_result()																					\
			{																										\
				bool overflow = false;																				\
				if(multiplication > ~(uint64)(0) - *unsigned_native_in_result) overflow = true;						\
				*unsigned_native_in_result += multiplication;														\
																													\
				if(overflow){																						\
					uint64 overflow_offset = result_offset + sizeof(uint64);										\
					while(true){																					\
						if(++(*(uint32 *)((byte *)result->buffer + overflow_offset))) break;						\
						overflow_offset += sizeof(uint32);															\
					}																								\
				}																									\
			}																										\
			/* define */

			add_to_result();
			if(first_index != second_index) add_to_result();

			#undef add_to_result
		}
	}

	big_number_squeeze_length(result);

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_square += time_stamp_counter() - performance_begin;
	#endif

	return true;
}

extern "C"
bool
big_number_shift_right(const unsigned_big_number * number, const uint64 shift, unsigned_big_number * result){
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	big_number_zero(result);

	if(big_number_is_zero(number)) return true;

	uint64 byte_shift = shift / 8;
	uint8 bit_shift = (uint8)(shift % 8);

	if(byte_shift >= number->length * sizeof(uint64)) return true;

	uint64 length = number->length * sizeof(uint64) - byte_shift;

	if(result->buffer_length * sizeof(uint64) < length){
		error("big_number_shift_right() - result buffer is too small");
		return false;
	}

	if(bit_shift == 0){
		memcpy(result->buffer, (byte *)number->buffer + byte_shift, (uint)length);
	}
	else {
		const uint64 segment_length = sizeof(uint64) - sizeof(byte);

		uint64 segment_count = length / segment_length;
		if(length % segment_length) segment_count++;

		/* Last segment - by bytes */
		segment_count--;

		for(uint64 segment_index = 0; segment_index < segment_count; segment_index++){
			uint64 number_offset = byte_shift + segment_index * segment_length;
			uint64 current_segment = *(uint64 *)((byte *)number->buffer + number_offset);
			current_segment >>= bit_shift;
			uint64 result_offset = segment_index * segment_length;
			*(uint64 *)((byte *)result->buffer + result_offset) = current_segment;
		}

		uint8 complement_shift = 8 - bit_shift;
		byte mask = 0xFF;
		mask >>= bit_shift;

		for(uint64 byte_index = 0; byte_index < length - segment_count * segment_length; byte_index++){
			uint64 byte_offset = byte_shift + segment_count * segment_length + byte_index;
			byte current = *((byte *)number->buffer + byte_offset);
			uint64 result_offset = segment_count * segment_length + byte_index;

			byte high = current >> bit_shift;
			*((byte *)result->buffer + result_offset) = high;

			if(result_offset){
				byte previous = current << complement_shift;
				previous |= *((byte *)result->buffer + result_offset - 1) & mask;
				*((byte *)result->buffer + result_offset - 1) = previous;
			}
		}
	}

	result->length = length / sizeof(uint64);
	if(length % sizeof(uint64)) result->length++;

	big_number_squeeze_length(result);

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_shift_right += time_stamp_counter() - performance_begin;
	#endif

	return true;
}

extern "C"
bool
big_number_shift_left(const unsigned_big_number * number, const uint64 shift, unsigned_big_number * result){
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	big_number_zero(result);

	if(big_number_is_zero(number)) return true;

	uint64 byte_shift = shift / 8;
	uint8 bit_shift = (uint8)(shift % 8);

	uint64 length = number->length * sizeof(uint64);

	if(length + byte_shift + (bit_shift?sizeof(byte):0) > result->buffer_length * sizeof(uint64)){
		error("big_number_shift_left() - result buffer is too small");
		return false;
	}

	if(bit_shift == 0){
		memcpy((byte *)result->buffer + byte_shift, number->buffer, (uint)length);
		length += byte_shift;
	}
	else {
		const uint64 segment_length = sizeof(uint64) - sizeof(byte);

		uint64 segment_count = length / segment_length;
		if(length % segment_length) segment_count++;

		/* Last segment - by bytes */
		segment_count--;

		for(int64 segment_index = segment_count - 1; segment_index >= 0; segment_index--){
			uint64 number_offset = segment_index * segment_length;
			uint64 current_segment = *(uint64 *)((byte *)number->buffer + number_offset);
			current_segment <<= bit_shift;
			uint64 result_offset = byte_shift + segment_index * segment_length;
			*(uint64 *)((byte *)result->buffer + result_offset) = current_segment;
		}

		uint8 complement_shift = 8 - bit_shift;
		byte mask = 0xFF;
		mask >>= complement_shift;

		for(uint64 byte_index = 0; byte_index < length - segment_count * segment_length; byte_index++){
			uint64 byte_offset = segment_count * segment_length + byte_index;
			byte current = *((byte *)number->buffer + byte_offset);
			uint64 result_offset = byte_shift + segment_count * segment_length + byte_index;

			byte low = current << bit_shift;
			low |= *((byte *)result->buffer + result_offset) & mask;
			*((byte *)result->buffer + result_offset) = low;

			byte next = current >> complement_shift;
			*((byte *)result->buffer + result_offset + 1) = next;
		}

		length += byte_shift + 1;
	}

	result->length = length / sizeof(uint64);
	if(length % sizeof(uint64)) result->length++;

	big_number_squeeze_length(result);

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_shift_left += time_stamp_counter() - performance_begin;
	#endif

	return true;
}

extern "C"
int64
big_number_compare(const unsigned_big_number * first, const unsigned_big_number * second){
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	int64 result;

	do{
		if(first->length > second->length) { result = (+1); break; }
		if(first->length < second->length) { result = (-1); break; }

		bool nested_break = false;
		for(int index = (int)first->length - 1; index >= 0; index--){
			if(first->buffer[index] > second->buffer[index]) { result = (+1); nested_break = true; break; }
			if(first->buffer[index] < second->buffer[index]) { result = (-1); nested_break = true; break; }
		}
		if(nested_break) break;

		result = (0);
	} while(null);

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_compare += time_stamp_counter() - performance_begin;
	#endif

	return result;
}

#endif

//**************************************************************************************************************************************************************************************************************************************
//************ SPECIAL REALIZATION - END ***********************************************************************************************************************************************************************************************
//**************************************************************************************************************************************************************************************************************************************




bool
big_number_bit_value(const unsigned_big_number * number, const uint64 index, bool * value){
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	if(index >= number->length * sizeof(uint64) * 8){
		error_uint64("big_number_bit_value() - bit index is too big. index = ", index);
		error_uint64("big_number_bit_value() - number->length = ", number->length);
		return false;
	}

	uint64 mask = 1;
	mask <<= index % (sizeof(uint64) * 8);

	if(number->buffer[index / (sizeof(uint64) * 8)] & mask) *value = true;
	else *value = false;

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_bit_value += time_stamp_counter() - performance_begin;
	#endif

	return true;
}

bool
big_number_add(unsigned_big_number * number, const unsigned_big_number * add){
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	bool result = big_number_add_to_offset(number, 0, add);

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_add_unsigned += time_stamp_counter() - performance_begin;
	#endif

	return result;
}

bool
big_number_add(signed_big_number * number, const signed_big_number * add, stack_structure * stack){
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	bool result = false;

	uint64 reserve = stack_reserve(stack);

	do {
		if(big_number_is_zero(add)){
			result = true;
			break;
		}

		if(big_number_is_zero(number)){
			if(!big_number_copy(add, number)) { error("big_number_add(signed) - error in big_number_copy() - 1"); break; }
			result = true;
			break;
		}

		if(number->sign == add->sign){
			if(!big_number_add(number->value, add->value)) { error("big_number_add(signed) - error in big_number_add()"); break; }
			result = true;
			break;
		}

		int64 comparision = big_number_compare(number->value, add->value);

		if(comparision == 0){
			big_number_zero(number);
			result = true;
			break;
		}

		if(comparision > 0){
			if(!big_number_subtract(number->value, add->value)) { error("big_number_add(signed) - error in big_number_subtract() - 1"); break; }
			number->sign *= comparision;
			result = true;
			break;
		}

		/* |number| < |add| */

		unsigned_big_number * temporary = big_number_create_unsigned(stack, add->value->length);
		if(!temporary) { error("big_number_add(signed) - error in big_number_create_unsigned(stack)"); break; }

		if(!big_number_copy(add->value, temporary)) { error("big_number_add(signed) - error in big_number_copy() - 2"); break; }
		if(!big_number_subtract(temporary, number->value)) { error("big_number_add(signed) - error in big_number_subtract() - 2"); break; }
		if(!big_number_copy(temporary, number->value)) { error("big_number_add(signed) - error in big_number_copy() - 3"); break; }

		number->sign *= comparision;

		result = true;
	} while(null);

	stack_restore(stack, reserve);

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_add_signed += time_stamp_counter() - performance_begin;
	#endif

	return result;
}

bool
big_number_add(real_big_number * number, const real_big_number * add, stack_structure * stack){
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	bool result = false;

	uint64 reserve = stack_reserve(stack);

	do {
		if(big_number_is_zero(add)){
			result = true;
			break;
		}

		if(big_number_is_zero(number)){
			result = big_number_copy(add, number);
			break;
		}

		signed_big_number signed_number;
		signed_number.sign = number->sign;
		signed_number.value = number->mantissa;

		signed_big_number signed_add;
		signed_add.sign = add->sign;
		signed_add.value = add->mantissa;

		if(number->exponent == add->exponent){
			result = big_number_add(&signed_number, &signed_add, stack);
			number->sign = signed_number.sign;
			if(number->sign == 0) number->exponent = 0;
			break;
		}

		const real_big_number * greater_exponent;
		uint64 difference;
		if(number->exponent > add->exponent){
			greater_exponent = number;
			difference = number->exponent - add->exponent;
		}
		else {
			greater_exponent = add;
			difference = add->exponent - number->exponent;
		}

		unsigned_big_number * shifted = big_number_create_unsigned(stack, greater_exponent->mantissa->length + (difference / (sizeof(uint64) * 8)) + 1);
		if(!shifted) { error("big_number_add(real) - error in big_number_create_unsigned(stack)"); break; }

		if(!big_number_shift_left(greater_exponent->mantissa, difference, shifted)) { error("big_number_add(real) - error in big_number_shift_left()"); break; }

		if(number->exponent > add->exponent) signed_number.value = shifted;
		else signed_add.value = shifted;

		if(!big_number_add(&signed_number, &signed_add, stack)) { error("big_number_add(real) - error in big_number_add(signed)"); break; }

		number->sign = signed_number.sign;
		if(number->sign == 0) number->exponent = 0;

		if(number->exponent > add->exponent) if(!big_number_copy(shifted, number->mantissa)) { error("big_number_add(real) - error in big_number_copy()"); break; }

		result = true;
	} while(null);

	stack_restore(stack, reserve);

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_add_real += time_stamp_counter() - performance_begin;
	#endif

	return result;
}

bool
big_number_squeeze_precision(real_big_number * number, const uint64 precision, const rounding_mode rounding, stack_structure * stack){
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	bool result = false;

	uint64 reserve = stack_reserve(stack);

	do {
		if(big_number_is_zero(number)){
			result = true;
			break;
		}

		uint64 precision_bit_length = precision * sizeof(uint64) * 8;

		uint64 number_bit_length = big_number_bit_length(number->mantissa);
		if(number_bit_length <= precision_bit_length){
			result = true;
			break;
		}

		unsigned_big_number * shifted = big_number_create_unsigned(stack, precision + 1);
		if(!shifted) { error("big_number_squeeze_precision() - error in big_number_create_unsigned(stack)"); break; }

		uint64 shift = number_bit_length - precision_bit_length;

		bool next_bit;

		if(rounding == rounding_nearest) if(!big_number_bit_value(number->mantissa, shift - 1, &next_bit)) { error("big_number_squeeze_precision() - error in big_number_bit_value()"); break; }

		if(!big_number_shift_right(number->mantissa, shift, shifted)) { error("big_number_squeeze_precision() - error in big_number_shift_right()"); break; }
		if(!big_number_copy(shifted, number->mantissa)) { error("big_number_squeeze_precision() - error in big_number_copy()"); break; }
		number->exponent += shift;

		/*	Rounding to nearest - if next (dropped) bit was 1, - we round it to greater,
			if 0 - to smaller.
		*/
		if(rounding == rounding_nearest){
			if(next_bit) if(!big_number_increment(number->mantissa)) { error("big_number_squeeze_precision() - error in big_number_increment() - 1"); break; }
		}
		else if(rounding == rounding_greater){
			if(!big_number_increment(number->mantissa)) { error("big_number_squeeze_precision() - error in big_number_increment() - 2"); break; }
		}

		/*	If mantissa became longer because of increment - call function again recursively.
			It can be only in case of all ones - 111...111, after which mantissa becomes 1000...000 - one bit longer,
			after which mantissa can not grow more by increment, so it can be only one recursive call.
		*/
		number_bit_length = big_number_bit_length(number->mantissa);
		if(number_bit_length > precision_bit_length){
			if(!big_number_squeeze_precision(number, precision, rounding, stack)) { error("big_number_squeeze_precision() - error in big_number_squeeze_precision()"); break; }
		}

		result = true;
	} while(null);

	stack_restore(stack, reserve);

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_squeeze_precision += time_stamp_counter() - performance_begin;
	#endif

	return result;
}

bool
big_number_reciprocal(const real_big_number * number, real_big_number * reciprocal, stack_structure * stack){
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	if(big_number_is_zero(number)){
		error("big_number_reciprocal() - number can not be zero");
		return false;
	}

	bool result = false;

	uint64 reserve = stack_reserve(stack);

	do {
		real_big_number * two = big_number_create_real(stack, 1);
		if(!two) { error("big_number_reciprocal() - error in big_number_create_real(two, stack)"); break; }
		real_big_number * guess = big_number_create_real(stack, reciprocal->mantissa->buffer_length);
		if(!guess) { error("big_number_reciprocal() - error in big_number_create_real(guess, stack)"); break; }
		real_big_number * operand = big_number_create_real(stack, number->mantissa->length + guess->mantissa->buffer_length);
		if(!operand) { error("big_number_reciprocal() - error in big_number_create_real(operand, stack)"); break; }
		real_big_number * new_guess = big_number_create_real(stack, operand->mantissa->buffer_length + guess->mantissa->buffer_length);
		if(!new_guess) { error("big_number_reciprocal() - error in big_number_create_real(new_guess, stack)"); break; }
		unsigned_big_number * difference = big_number_create_unsigned(stack, guess->mantissa->buffer_length);
		if(!difference) { error("big_number_reciprocal() - error in big_number_create_unsigned(difference, stack)"); break; }
		unsigned_big_number * threshold = big_number_create_unsigned(stack, 1);
		if(!threshold) { error("big_number_reciprocal() - error in big_number_create_unsigned(threshold, stack)"); break; }
		unsigned_big_number * floor = big_number_create_unsigned(stack, 2);
		if(!floor) { error("big_number_reciprocal() - error in big_number_create_unsigned(floor, stack)"); break; }

		big_number_set(two, (+1), 2, 0);

		big_number_set(threshold, 2);

		uint64 number_bit_length = big_number_bit_length(number->mantissa);

		/*	The Newton - Raphson algorithm:

			Next guess x1 = x0 - (f(x0) / f'(x0)). Our function is f(x) = n - (1 / x), where n - input number. We have
			to find f(x) == 0 - this value of x is reciprocal of n. f'(x) = 1 / x^2.

			x1 = x0 - (n - (1 / x0)) / (1 / x0^2) = x0 - (n - (1 / x0)) * x0^2 = x0 - n * x0^2 + x0 =
			= 2 * x0 - n * x0^2 = x0 * (2 - n * x0)

			Initial guess has to hold:

			(2 - n * x0) > 0

			Or else, algorithm will give negative next guess - function f(x) = n - (1 / x) has point of gap in x == 0.

			We can represent number as n = k * 2^(b + e), where (k < 1) is normalized mantissa of number;
			b - bit length of non-normalized mantissa; e - exponent. So, initial guess has to hold:

			x0 < (1 / k) * 2^(1 - (b + e))

			(1 / k) is always greater then 1, so we set it to 2^(1 - (b + e)).
		*/

		big_number_set(guess, (+1), 1, 1 - ((int64)number_bit_length + number->exponent));

		bool nested_break = false;
		while(true){
			if(!big_number_multiplicate(number, guess, operand, stack)) { error("big_number_reciprocal() - error in big_number_multiplicate(number, guess, operand, stack)"); nested_break = true; break; }
			if(!big_number_squeeze_precision(operand, guess->mantissa->buffer_length, rounding_nearest, stack)) { error("big_number_reciprocal() - error in big_number_squeeze_precision(operand, guess->mantissa->buffer_length, rounding_nearest, stack)"); nested_break = true; break; }
			operand->sign *= (-1);
			if(!big_number_add(operand, two, stack)) { error("big_number_reciprocal() - error in big_number_add(operand, two, stack)"); nested_break = true; break; }
			if(!big_number_multiplicate(operand, guess, new_guess, stack)) { error("big_number_reciprocal() - error in big_number_multiplicate(operand, guess, new_guess, stack)"); nested_break = true; break; }
			if(!big_number_squeeze_precision(new_guess, guess->mantissa->buffer_length, rounding_nearest, stack)) { error("big_number_reciprocal() - error in big_number_squeeze_precision(new_guess, guess->mantissa->buffer_length, rounding_nearest, stack)"); nested_break = true; break; }

			if(new_guess->exponent == guess->exponent){
				if(!big_number_copy(new_guess->mantissa, difference)) { error("big_number_reciprocal() - error in big_number_add(&signed_difference, &signed_guess, stack)"); nested_break = true; break; }

				signed_big_number signed_difference;
				signed_difference.sign = (+1);
				signed_difference.value = difference;

				signed_big_number signed_guess;
				signed_guess.sign = (-1);
				signed_guess.value = guess->mantissa;

				if(!big_number_add(&signed_difference, &signed_guess, stack)) { error("big_number_reciprocal() - error in big_number_add(&signed_difference, &signed_guess, stack)"); nested_break = true; break; }

				if(big_number_compare(difference, threshold) <= 0) break;
			}

			if(!big_number_copy(new_guess, guess)) { error("big_number_reciprocal() - error in big_number_copy(new_guess, guess)"); nested_break = true; break; }
		}
		if(nested_break) break;

		/*	This algorithm gives value of reciprocal +/- little error of rounding. This minus is unacceptable for us -
			because we use this reciprocal in divide - we multiplicate it on dividend and take floor.
			Rounded reciprocal has to be minimal greater than real reciprocal.
			We adjust it here by checking: floor(number * reciprocal) == 1.
		*/

		while(true){
			if(!big_number_multiplicate(number, new_guess, operand, stack)) { error("big_number_reciprocal() - error in big_number_multiplicate(number, new_guess, operand, stack)"); nested_break = true; break; }
			if(!big_number_floor(operand, floor)) { error("big_number_reciprocal() - error in big_number_floor(operand, floor)"); nested_break = true; break; }
			if(big_number_is_one(floor)) break;

			if(!big_number_increment(new_guess->mantissa)) { error("big_number_reciprocal() - error in big_number_increment(new_guess->mantissa)"); nested_break = true; break; }

			uint64 new_guess_bit_length = big_number_bit_length(new_guess->mantissa);
			if(new_guess_bit_length > guess->mantissa->buffer_length * sizeof(uint64) * 8){
				if(!big_number_squeeze_precision(new_guess, guess->mantissa->buffer_length, rounding_nearest, stack)) { error("big_number_reciprocal() - error in big_number_squeeze_precision(new_guess, guess->mantissa->buffer_length, rounding_nearest, stack)"); nested_break = true; break; }
			}
		}
		if(nested_break) break;

		if(!big_number_copy(new_guess, reciprocal)) { error("big_number_reciprocal() - error in big_number_copy(new_guess, reciprocal)"); break; }

		result = true;
	} while(null);

	stack_restore(stack, reserve);

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_reciprocal += time_stamp_counter() - performance_begin;
	#endif

	return result;
}

bool
big_number_floor(const real_big_number * number, unsigned_big_number * floor){
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	int64 mantissa_bit_length = big_number_bit_length(number->mantissa);
	if(mantissa_bit_length + number->exponent > (int64)(floor->buffer_length * sizeof(uint64) * 8)){
		error_uint64("big_number_floor() - floor part is greater then buffer. floor->buffer_length = ", floor->buffer_length);
		return false;
	}

	if(number->exponent > 0){
		if(!big_number_shift_left(number->mantissa, number->exponent, floor)) { error("big_number_floor() - error in big_number_shift_left(number->mantissa, number->exponent, floor)"); return false; }
	}
	else if(number->exponent < 0){
		if(!big_number_shift_right(number->mantissa, (-1) * number->exponent, floor)) { error("big_number_floor() - error in big_number_shift_right(number->mantissa, (-1) * number->exponent, floor)"); return false; }
	}
	else {
		if(!big_number_copy(number->mantissa, floor)) { error("big_number_floor() - error in big_number_copy(number->mantissa, floor)"); return false; }
	}

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_floor += time_stamp_counter() - performance_begin;
	#endif

	return true;
}

bool
big_number_multiplicate(const unsigned_big_number * first, const unsigned_big_number * second, unsigned_big_number * result, stack_structure * stack){
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	bool function_result = false;

	uint64 reserve = stack_reserve(stack);

	do {
		/* Threshold from which Karatsuba multiplication gives economy of time */
		uint64 threshold;

		/* Microsoft Visual Studio x86-64 */
		#if defined(_M_AMD64)
			threshold = 37;
		#else
			threshold = 15;
		#endif

		if(first->length * second->length < threshold * threshold){
			function_result = big_number_multiplicate_simple(first, second, result);
			break;
		}

		/*	Multiplicate by Karatsuba:

			a = a1*D + a0
			b = b1*D + b0

			a*b = a1*b1*D^2 + (a1*b0 + a0*b1)*D + a0*b0

			(a1 + a0)*(b1 + b0) = a1*b1 + a1*b0 + a0*b1 + a0*b0
			a1*b0 + a0*b1 = (a1 + a0)*(b1 + b0) - a1*b1 - a0*b0

		*/

		big_number_zero(result);

		if(big_number_is_zero(first) || big_number_is_zero(second)){
			function_result = true;
			break;
		}

		uint64 result_length = first->length + second->length;

		if(result_length > result->buffer_length){
			error("big_number_multiplicate(unsigned) - result buffer is too small");
			break;
		}

		uint64 greater_length = greater(first->length, second->length);

		/* base for splitting numbers on two parts */
		uint64 base = greater_length / 2;
		if(greater_length % 2) base++;

		/* Split first and second on two parts */
		unsigned_big_number first_0;
		first_0.buffer_length = less(base, first->buffer_length);
		first_0.length = first_0.buffer_length;
		first_0.buffer = first->buffer;
		big_number_squeeze_length(&first_0);

		unsigned_big_number first_1;
		if(first->buffer_length > base){
			first_1.buffer_length = less(base, first->buffer_length - base);
			first_1.length = first_1.buffer_length;
			first_1.buffer = first->buffer + base;
		}
		else {
			uint64 buffer = 0;
			first_1.buffer_length = 1;
			first_1.length = 1;
			first_1.buffer = &buffer;
		}
		big_number_squeeze_length(&first_1);

		unsigned_big_number second_0;
		second_0.buffer_length = less(base, second->buffer_length);
		second_0.length = second_0.buffer_length;
		second_0.buffer = second->buffer;
		big_number_squeeze_length(&second_0);

		unsigned_big_number second_1;
		if(second->buffer_length > base){
			second_1.buffer_length = less(base, second->buffer_length - base);
			second_1.length = second_1.buffer_length;
			second_1.buffer = second->buffer + base;
		}
		else {
			uint64 buffer = 0;
			second_1.buffer_length = 1;
			second_1.length = 1;
			second_1.buffer = &buffer;
		}
		big_number_squeeze_length(&second_1);

		unsigned_big_number * first_0_second_0 = big_number_create_unsigned(stack, first_0.length + second_0.length + 1);
		if(!first_0_second_0) { error("big_number_multiplicate(unsigned) - error in big_number_create_unsigned(stack) - 1"); break; }

		#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
		big_numbers_performance_multiplicate_unsigned += time_stamp_counter() - performance_begin;
		#endif

		if(!big_number_multiplicate(&first_0, &second_0, first_0_second_0, stack)) { error("big_number_multiplicate(unsigned) - error in big_number_multiplicate(&first_0, &second_0, first_0_second_0, stack)"); break; }

		#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
		performance_begin = time_stamp_counter();
		#endif

		unsigned_big_number * first_1_second_1 = big_number_create_unsigned(stack, first_1.length + second_1.length + 1);
		if(!first_1_second_1) { error("big_number_multiplicate(unsigned) - error in big_number_create_unsigned(stack) - 2"); break; }

		#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
		big_numbers_performance_multiplicate_unsigned += time_stamp_counter() - performance_begin;
		#endif

		if(!big_number_multiplicate(&first_1, &second_1, first_1_second_1, stack)) { error("big_number_multiplicate(unsigned) - error in big_number_multiplicate(&first_1, &second_1, first_1_second_1, stack)"); break; }

		#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
		performance_begin = time_stamp_counter();
		#endif

		unsigned_big_number * summa_first = big_number_create_unsigned(stack, greater(first_0.length, first_1.length) + 1);
		if(!summa_first) { error("big_number_multiplicate(unsigned) - error in big_number_create_unsigned(stack) - 3"); break; }

		if(!big_number_copy(&first_0, summa_first)) { error("big_number_multiplicate(unsigned) - error in big_number_copy(&first_0, summa_first)"); break; }
		if(!big_number_add(summa_first, &first_1)) { error("big_number_multiplicate(unsigned) - error in big_number_add(summa_first, &first_1)"); break; }

		unsigned_big_number * summa_second = big_number_create_unsigned(stack, greater(second_0.length, second_1.length) + 1);
		if(!summa_second) { error("big_number_multiplicate(unsigned) - error in big_number_create_unsigned(stack) - 4"); break; }

		if(!big_number_copy(&second_0, summa_second)) { error("big_number_multiplicate(unsigned) - error in big_number_copy(&second_0, summa_second)"); break; }
		if(!big_number_add(summa_second, &second_1)) { error("big_number_multiplicate(unsigned) - error in big_number_add(summa_second, &second_1)"); break; }

		unsigned_big_number * operand = big_number_create_unsigned(stack, summa_first->length + summa_second->length + 1);
		if(!operand) { error("big_number_multiplicate(unsigned) - error in big_number_create_unsigned(stack) - 5"); break; }

		#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
		big_numbers_performance_multiplicate_unsigned += time_stamp_counter() - performance_begin;
		#endif

		if(!big_number_multiplicate(summa_first, summa_second, operand, stack)) { error("big_number_multiplicate(unsigned) - error in big_number_multiplicate(summa_first, summa_second, operand, stack)"); break; }

		#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
		performance_begin = time_stamp_counter();
		#endif

		if(!big_number_subtract(operand, first_0_second_0)) { error("big_number_multiplicate(unsigned) - error in big_number_subtract(operand, first_0_second_0)"); break; }
		if(!big_number_subtract(operand, first_1_second_1)) { error("big_number_multiplicate(unsigned) - error in big_number_subtract(operand, first_1_second_1)"); break; }

		if(!big_number_add_to_offset(result, 0, first_0_second_0)) { error("big_number_multiplicate(unsigned) - error in big_number_add_to_offset(result, 0, first_0_second_0)"); break; }
		if(!big_number_add_to_offset(result, base, operand)) { error("big_number_multiplicate(unsigned) - error in big_number_add_to_offset(result, base, operand)"); break; }
		if(!big_number_add_to_offset(result, base * 2, first_1_second_1)) { error("big_number_multiplicate(unsigned) - error in big_number_add_to_offset(result, base * 2, first_1_second_1)"); break; }

		function_result = true;
	} while(null);

	stack_restore(stack, reserve);

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_multiplicate_unsigned += time_stamp_counter() - performance_begin;
	#endif

	return function_result;
}

bool
big_number_multiplicate(const signed_big_number * first, const signed_big_number * second, signed_big_number * result, stack_structure * stack){
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	if(big_number_is_zero(first) || big_number_is_zero(second)){
		big_number_zero(result);
	}
	else {
		if(!big_number_multiplicate(first->value, second->value, result->value, stack)) { error("big_number_multiplicate(signed) - error in big_number_multiplicate(unsigned, first->value, second->value, result->value, stack)"); return false; }
		result->sign = first->sign * second->sign;
	}

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_multiplicate_signed += time_stamp_counter() - performance_begin;
	#endif

	return true;
}

bool
big_number_multiplicate(const real_big_number * first, const real_big_number * second, real_big_number * result, stack_structure * stack){
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	if(big_number_is_zero(first) || big_number_is_zero(second)){
		big_number_zero(result);
	}
	else {
		if(!big_number_multiplicate(first->mantissa, second->mantissa, result->mantissa, stack)) { error("big_number_multiplicate(real) - error in big_number_multiplicate(first->mantissa, second->mantissa, result->mantissa)"); return false; }
		result->sign = first->sign * second->sign;
		result->exponent = first->exponent + second->exponent;
	}

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_multiplicate_real += time_stamp_counter() - performance_begin;
	#endif

	return true;
}

bool
big_number_power_by_modulus(const unsigned_big_number * number, const unsigned_big_number * degree, const unsigned_big_number * modulus, const real_big_number * modulus_reciprocal, unsigned_big_number * result, stack_structure * stack){
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	bool function_result = false;

	uint64 reserve = stack_reserve(stack);

	do {
		if(big_number_is_zero(modulus)){
			error("big_number_power_by_modulus(reciprocal) - modulus can not be zero");
			break;
		}

		if(big_number_is_zero(number) && big_number_is_zero(degree)){
			error("big_number_power_by_modulus(reciprocal) - number and degree are zero - result undefined");
			break;
		}

		if(big_number_is_zero(number)){
			big_number_zero(result);
			function_result = true;
			break;
		}

		if(big_number_is_zero(degree)){
			if(big_number_is_one(modulus)){
				big_number_zero(result);
				function_result = true;
				break;
			}

			big_number_set(result, 1);
			function_result = true;
			break;
		}

		unsigned_big_number * previous_multiplier = big_number_create_unsigned(stack, greater(modulus->length, number->length));
		if(!previous_multiplier) { error("big_number_power_by_modulus(reciprocal) - error in big_number_create_unsigned(previous_multiplier, stack)"); break; }
		unsigned_big_number * multiplier = big_number_create_unsigned(stack, previous_multiplier->buffer_length * 2);
		if(!multiplier) { error("big_number_power_by_modulus(reciprocal) - error in big_number_create_unsigned(multiplier, stack)"); break; }
		unsigned_big_number * operand = big_number_create_unsigned(stack, greater(modulus->length, number->length) + modulus->length);
		if(!operand) { error("big_number_power_by_modulus(reciprocal) - error in big_number_create_unsigned(operand, stack)"); break; }

		const uint64 uint64_bit_length = sizeof(uint64) * 8;
		big_number_set(result, 1);

		uint64 previous_bit_index = 0;
		if(!big_number_copy(number, previous_multiplier)) { error("big_number_power_by_modulus(reciprocal) - error in big_number_copy(number, previous_multiplier)"); break; }
		if(!big_number_copy(number, multiplier)) { error("big_number_power_by_modulus(reciprocal) - error in big_number_copy(number, multiplier)"); break; }

		bool nested_break = false;
		for(uint64 index = 0; index < degree->length; index++){
			uint64 mask = 1;
			for(uint64 m = 0; m < uint64_bit_length; m++){
				uint64 bit_index = index * uint64_bit_length + m;
				if(degree->buffer[index] & mask){
					for(uint64 i = previous_bit_index; i < bit_index; i++){
						if(!big_number_square(previous_multiplier, multiplier)) { error("big_number_power_by_modulus(reciprocal) - error in big_number_square(previous_multiplier, multiplier)"); nested_break = true; break; }
						if(!big_number_divide(multiplier, modulus, modulus_reciprocal, null, previous_multiplier, stack)) { error("big_number_power_by_modulus(reciprocal) - error in big_number_divide(multiplier, modulus, modulus_reciprocal, null, previous_multiplier, stack)"); nested_break = true; break; }
						if(!big_number_copy(previous_multiplier, multiplier)) { error("big_number_power_by_modulus(reciprocal) - error in big_number_copy(previous_multiplier, multiplier)"); nested_break = true; break; }

						previous_bit_index++;
					}
					if(nested_break) break;

					if(!big_number_multiplicate(result, multiplier, operand, stack)) { error("big_number_power_by_modulus(reciprocal) - error in big_number_multiplicate(result, multiplier, operand)"); nested_break = true; break; }
					if(!big_number_divide(operand, modulus, modulus_reciprocal, null, result, stack)) { error("big_number_power_by_modulus(reciprocal) - error in big_number_divide(operand, modulus, modulus_reciprocal, null, result, stack)"); nested_break = true; break; }
				}

				mask <<= 1;
			}
			if(nested_break) break;
		}
		if(nested_break) break;

		function_result = true;
	} while(null);

	stack_restore(stack, reserve);

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_power_by_modulus_reciprocal += time_stamp_counter() - performance_begin;
	#endif

	return function_result;
}

bool
big_number_power_by_modulus(const unsigned_big_number * number, const unsigned_big_number * degree, const unsigned_big_number * modulus, unsigned_big_number * result, stack_structure * stack){
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	bool function_result = false;

	uint64 reserve = stack_reserve(stack);

	do {
		real_big_number * modulus_reciprocal = big_number_create_real(stack, greater(modulus->length, number->length) * 2 + 1);
		if(!modulus_reciprocal) { error("big_number_power_by_modulus() - error in big_number_create_real(modulus_reciprocal, stack)"); break; }

		const_real_big_number real_modulus;
		real_modulus.sign = (+1);
		real_modulus.exponent = 0;
		real_modulus.mantissa = modulus;

		if(!big_number_reciprocal((real_big_number *)&real_modulus, modulus_reciprocal, stack)) { error("big_number_power_by_modulus() - error in big_number_reciprocal((real_big_number *)&real_modulus, modulus_reciprocal, stack)"); break; }

		if(!big_number_power_by_modulus(number, degree, modulus, modulus_reciprocal, result, stack)) { error("big_number_power_by_modulus() - error in big_number_power_by_modulus(number, degree, modulus, modulus_reciprocal, result, stack)"); break; }

		function_result = true;
	} while(null);

	stack_restore(stack, reserve);

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_power_by_modulus += time_stamp_counter() - performance_begin;
	#endif

	return function_result;
}

bool
big_number_divide(const unsigned_big_number * dividend, const unsigned_big_number * divider, const real_big_number * divider_reciprocal, unsigned_big_number * quotient, unsigned_big_number * residue, stack_structure * stack){
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	bool result = false;

	uint64 reserve = stack_reserve(stack);

	do {
		real_big_number * operand = big_number_create_real(stack, dividend->length + divider_reciprocal->mantissa->length);
		if(!operand) { error("big_number_divide(reciprocal) - error in big_number_create_real(operand, stack)"); break; }
		unsigned_big_number * floor = big_number_create_unsigned(stack, operand->mantissa->buffer_length);
		if(!floor) { error("big_number_divide(reciprocal) - error in big_number_create_unsigned(floor, stack)"); break; }

		unsigned_big_number * subtract = null;

		if(residue){
			subtract = big_number_create_unsigned(stack, operand->mantissa->buffer_length);
			if(!subtract) { error("big_number_divide(reciprocal) - error in big_number_create_unsigned(subtract, stack)"); break; }
		}

		if(!big_number_multiplicate(dividend, divider_reciprocal->mantissa, operand->mantissa, stack)) { error("big_number_divide(reciprocal) - error in big_number_multiplicate(dividend, divider_reciprocal->mantissa, operand->mantissa)"); break; }
		operand->sign = (+1);
		operand->exponent = divider_reciprocal->exponent;

		if(!big_number_floor(operand, floor)) { error("big_number_divide(reciprocal) - error in big_number_floor(operand, floor)"); break; }

		if(quotient) if(!big_number_copy(floor, quotient)) { error("big_number_divide(reciprocal) - error in big_number_copy(floor, quotient)"); break; }

		if(residue){
			if(!big_number_multiplicate(floor, divider, operand->mantissa, stack)) { error("big_number_divide(reciprocal) - error in big_number_multiplicate(floor, divider, operand->mantissa)"); break; }
			if(!big_number_copy(dividend, subtract)) { error("big_number_divide(reciprocal) - error in big_number_copy(dividend, subtract)"); break; }
			if(!big_number_subtract(subtract, operand->mantissa)) { error("big_number_divide(reciprocal) - error in big_number_subtract(subtract, operand->mantissa)"); break; }
			if(!big_number_copy(subtract, residue)) { error("big_number_divide(reciprocal) - error in big_number_copy(subtract, residue)"); break; }
		}

		result = true;
	} while(null);

	stack_restore(stack, reserve);

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_divide_reciprocal += time_stamp_counter() - performance_begin;
	#endif

	return result;
}

bool
big_number_divide(const unsigned_big_number * dividend, const unsigned_big_number * divider, unsigned_big_number * quotient, unsigned_big_number * residue, stack_structure * stack){
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	bool result = false;

	uint64 reserve = stack_reserve(stack);

	do {
		real_big_number * divider_reciprocal = big_number_create_real(stack, dividend->length + 1);
		if(!divider_reciprocal) { error("big_number_divide() - error in big_number_create_real(divider_reciprocal, stack)"); break; }

		const_real_big_number real_divider;
		real_divider.sign = (+1);
		real_divider.exponent = 0;
		real_divider.mantissa = divider;

		if(!big_number_reciprocal((real_big_number *)&real_divider, divider_reciprocal, stack)) { error("big_number_divide() - error in big_number_reciprocal((real_big_number *)&real_divider, divider_reciprocal, stack)"); break; }

		if(!big_number_divide(dividend, divider, divider_reciprocal, quotient, residue, stack)) { error("big_number_divide() - error in big_number_divide(dividend, divider, divider_reciprocal, quotient, residue, stack)"); break; }

		result = true;
	} while(null);

	stack_restore(stack, reserve);

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_divide += time_stamp_counter() - performance_begin;
	#endif

	return result;
}

bool
big_number_extended_euclid(const unsigned_big_number * first, const unsigned_big_number * second, unsigned_big_number * greatest_common_divider, signed_big_number * first_bezu, signed_big_number * second_bezu, stack_structure * stack){
	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	uint64 performance_begin = time_stamp_counter();
	#endif

	bool result = false;

	uint64 reserve = stack_reserve(stack);

	do {
		unsigned_big_number * dividend = big_number_create_unsigned(stack, first->length);
		if(!dividend) { error("big_number_extended_euclid() - error in big_number_create_unsigned(dividend, stack)"); break; }
		unsigned_big_number * divider = big_number_create_unsigned(stack, second->length);
		if(!divider) { error("big_number_extended_euclid() - error in big_number_create_unsigned(divider, stack)"); break; }
		unsigned_big_number * residue = big_number_create_unsigned(stack, divider->buffer_length);
		if(!residue) { error("big_number_extended_euclid() - error in big_number_create_unsigned(residue, stack)"); break; }

		unsigned_big_number * quotient = null;

		signed_big_number * first_bezu_minus_two = null;
		signed_big_number * first_bezu_minus_one = null;
		signed_big_number * first_bezu_current = null;

		signed_big_number * second_bezu_minus_two = null;
		signed_big_number * second_bezu_minus_one = null;
		signed_big_number * second_bezu_current = null;

		if(first_bezu || second_bezu){
			quotient = big_number_create_unsigned(stack, dividend->buffer_length);
			if(!quotient) { error("big_number_extended_euclid() - error in big_number_create_unsigned(quotient, stack)"); break; }
		}

		if(first_bezu){
			first_bezu_minus_two = big_number_create_signed(stack, dividend->buffer_length);
			if(!first_bezu_minus_two) { error("big_number_extended_euclid() - error in big_number_create_signed(first_bezu_minus_two, stack)"); break; }
			first_bezu_minus_one = big_number_create_signed(stack, dividend->buffer_length);
			if(!first_bezu_minus_one) { error("big_number_extended_euclid() - error in big_number_create_signed(first_bezu_minus_one, stack)"); break; }
			first_bezu_current = big_number_create_signed(stack, dividend->buffer_length * 2);
			if(!first_bezu_current) { error("big_number_extended_euclid() - error in big_number_create_signed(first_bezu_current, stack)"); break; }
		}

		if(second_bezu){
			second_bezu_minus_two = big_number_create_signed(stack, dividend->buffer_length);
			if(!second_bezu_minus_two) { error("big_number_extended_euclid() - error in big_number_create_signed(second_bezu_minus_two, stack)"); break; }
			second_bezu_minus_one = big_number_create_signed(stack, dividend->buffer_length);
			if(!second_bezu_minus_one) { error("big_number_extended_euclid() - error in big_number_create_signed(second_bezu_minus_one, stack)"); break; }
			second_bezu_current = big_number_create_signed(stack, dividend->buffer_length * 2);
			if(!second_bezu_current) { error("big_number_extended_euclid() - error in big_number_create_signed(second_bezu_current, stack)"); break; }
		}

		/* Initial bezu values - for correct formula calculation */

		if(first_bezu){
			big_number_set(first_bezu_minus_two, (+1), 1);
			big_number_set(first_bezu_minus_one,  (0), 0);
		}

		if(second_bezu){
			big_number_set(second_bezu_minus_two,  (0), 0);
			big_number_set(second_bezu_minus_one, (+1), 1);
		}

		if(!big_number_copy(first, dividend)) { error("big_number_extended_euclid() - error in big_number_copy(first, dividend)"); break; }
		if(!big_number_copy(second, divider)) { error("big_number_extended_euclid() - error in big_number_copy(second, divider)"); break; }

		bool nested_break = false;
		while(true){
			if(!big_number_divide(dividend, divider, quotient, residue, stack)) { error("big_number_extended_euclid() - error in big_number_divide(dividend, divider, quotient, residue, stack)"); nested_break = true; break; }

			/* greatest common divider found! */
			if(big_number_is_zero(residue)){
				if(greatest_common_divider) if(!big_number_copy(divider, greatest_common_divider)) { error("big_number_extended_euclid() - error in big_number_copy(divider, greatest_common_divider)"); nested_break = true; break; }
				if(first_bezu) if(!big_number_copy(first_bezu_minus_one, first_bezu)) { error("big_number_extended_euclid() - error in big_number_copy(first_bezu_minus_one, first_bezu)"); nested_break = true; break; }
				if(second_bezu) if(!big_number_copy(second_bezu_minus_one, second_bezu)) { error("big_number_extended_euclid() - error in big_number_copy(second_bezu_minus_one, second_bezu)"); nested_break = true; break; }
				break;
			}

			/* bezu */

			signed_big_number signed_quotient;

			if(first_bezu || second_bezu){
				signed_quotient.value = quotient;

				if(big_number_is_zero(quotient)) signed_quotient.sign = (0);
				else signed_quotient.sign = (-1);
			}

			if(first_bezu){
				if(!big_number_multiplicate(&signed_quotient, first_bezu_minus_one, first_bezu_current, stack)) { error("big_number_extended_euclid() - error in big_number_multiplicate(&signed_quotient, first_bezu_minus_one, first_bezu_current)"); nested_break = true; break; }
				if(!big_number_add(first_bezu_current, first_bezu_minus_two, stack)) { error("big_number_extended_euclid() - error in big_number_add(first_bezu_current, first_bezu_minus_two, stack)"); nested_break = true; break; }
			}

			if(second_bezu){
				if(!big_number_multiplicate(&signed_quotient, second_bezu_minus_one, second_bezu_current, stack)) { error("big_number_extended_euclid() - error in big_number_multiplicate(&signed_quotient, second_bezu_minus_one, second_bezu_current)"); nested_break = true; break; }
				if(!big_number_add(second_bezu_current, second_bezu_minus_two, stack)) { error("big_number_extended_euclid() - error in big_number_add(second_bezu_current, second_bezu_minus_two, stack)"); nested_break = true; break; }
			}

			/* let's go to the next iteration */

			if(!big_number_copy(divider, dividend)) { error("big_number_extended_euclid() - error in big_number_copy(divider, dividend)"); nested_break = true; break; }
			if(!big_number_copy(residue, divider)) { error("big_number_extended_euclid() - error in big_number_copy(residue, divider)"); nested_break = true; break; }

			if(first_bezu){
				if(!big_number_copy(first_bezu_minus_one, first_bezu_minus_two)) { error("big_number_extended_euclid() - error in big_number_copy(first_bezu_minus_one, first_bezu_minus_two)"); nested_break = true; break; }
				if(!big_number_copy(first_bezu_current, first_bezu_minus_one)) { error("big_number_extended_euclid() - error in big_number_copy(first_bezu_current, first_bezu_minus_one)"); nested_break = true; break; }
			}

			if(second_bezu){
				if(!big_number_copy(second_bezu_minus_one, second_bezu_minus_two)) { error("big_number_extended_euclid() - error in big_number_copy(second_bezu_minus_one, second_bezu_minus_two)"); nested_break = true; break; }
				if(!big_number_copy(second_bezu_current, second_bezu_minus_one)) { error("big_number_extended_euclid() - error in big_number_copy(second_bezu_current, second_bezu_minus_one)"); nested_break = true; break; }
			}
		}
		if(nested_break) break;

		result = true;
	} while(null);

	stack_restore(stack, reserve);

	#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	big_numbers_performance_extended_euclid += time_stamp_counter() - performance_begin;
	#endif

	return result;
}




/*********************************************************************************************************************************/
/************************************************** BIG_NUMBERS_DEBUG ************************************************************/
/*********************************************************************************************************************************/

#if defined(BIG_NUMBERS_DEBUG)

proc
big_number_print_sign(const signed_big_number * number){
	if(!number){
		error("zero pointer");
		return;
	}

	if(number->sign > 0) error("sign: (+)");
	else if(number->sign < 0) error("sign: (-)");
	else error("sign: (0)");
}

proc
big_number_print_sign(const real_big_number * number){
	if(!number){
		error("zero pointer");
		return;
	}

	if(number->sign > 0) error("sign: (+)");
	else if(number->sign < 0) error("sign: (-)");
	else error("sign: (0)");
}

proc
big_number_print_exponent(const real_big_number * number){
	if(!number){
		error("zero pointer");
		return;
	}

	if(number->exponent > 0) error_uint64("exponent = +", number->exponent);
	else if(number->exponent < 0) error_uint64("exponent = -", (-1) * number->exponent);
	else error("exponent = 0");
}

proc
big_number_print_binary(const unsigned_big_number * number){
	if(!number){
		error("zero pointer");
		return;
	}

	if(number->length == 0){
		error("0");
		return;
	}

	uint64 buffer_length = (uint64)number->length * sizeof(uint64) * 8 + 1;
	char * buffer = (char *)memory_allocate((uint)buffer_length);
	if(!buffer) return;

	uint64 buffer_index = 0;
	for(int64 i = number->length - 1; i >= 0; i--){
		uint64 current_segment = number->buffer[i];
		for(int m = sizeof(uint64) - 1; m >= 0; m--){
			byte current_byte = *((byte *)&current_segment + m);

			byte mask = 0x80;
			for(int n = 7; n >= 0; n--){
				if(current_byte & mask) buffer[buffer_index++] = '1';
				else buffer[buffer_index++] = '0';

				mask >>= 1;
			}
		}
	}
	buffer[buffer_index] = 0;

	error(buffer);




	memory_free
	(
		buffer,		// generic * address
		true		// const bool erase
					// bool executing_of_error
	);
}




proc
big_number_print_binary(const signed_big_number * number){
	if(!number){
		error("zero pointer");
		return;
	}

	big_number_print_sign(number);
	big_number_print_binary(number->value);
}




proc
big_number_print_binary(const real_big_number * number){
	if(!number){
		error("zero pointer");
		return;
	}

	big_number_print_sign(number);
	big_number_print_exponent(number);
	big_number_print_binary(number->mantissa);
}




proc
big_number_print_hexadecimal(const unsigned_big_number * number){
	if(!number){
		error("zero pointer");
		return;
	}

	if(number->length == 0){
		error("0");
		return;
	}

	error_uint64("number->length = ", number->length);

	uint64 buffer_length = (uint64)number->length * sizeof(uint64) * 2 + 1;
	char * buffer = (char *)memory_allocate((uint)buffer_length);
	if(!buffer) return;

	uint64 buffer_index = 0;
	for(int64 i = number->length - 1; i >= 0; i--){
		uint64 current_segment = number->buffer[i];
		for(int m = sizeof(uint64) - 1; m >= 0; m--){
			byte current_byte = *((byte *)&current_segment + m);
			byte low_digit = current_byte & 0x0F;
			byte high_digit = current_byte >> 4;

			if(high_digit <= 9) buffer[buffer_index] = '0' + high_digit;
			else buffer[buffer_index] = 'A' + high_digit - 0x0A;
			buffer_index++;

			if(low_digit <= 9) buffer[buffer_index] = '0' + low_digit;
			else buffer[buffer_index] = 'A' + low_digit - 0x0A;
			buffer_index++;
		}
	}
	buffer[buffer_index] = 0;

	error(buffer);




	memory_free
	(
		buffer,		// generic * address
		true		// const bool erase
					// bool executing_of_error
	);
}




proc
big_number_print_hexadecimal(const signed_big_number * number){
	if(!number){
		error("zero pointer");
		return;
	}

	big_number_print_sign(number);
	big_number_print_hexadecimal(number->value);
}




proc
big_number_print_hexadecimal(const real_big_number * number){
	if(!number){
		error("zero pointer");
		return;
	}

	big_number_print_sign(number);
	big_number_print_exponent(number);
	big_number_print_hexadecimal(number->mantissa);
}

#endif

/*********************************************************************************************************************************/
/************************************************* BIG_NUMBERS_DEBUG - END *******************************************************/
/*********************************************************************************************************************************/
