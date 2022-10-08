#pragma once

#include "..\..\common\generic.h"
#include "..\stack\stack.h"

/*	Structure, containing unsigned big number has three members:

	length - contains current count of significant uint64's segments in buffer (higher must be zeros);
	buffer_length - maximum count of uint64's thar buffer can contain - specified on creation, can not be zero;
	buffer - array of uint64's.

	Intel byte and element order: the least significant byte is in a first cell of memory, the most - in the last.
	The least significant uint64 is in a first element of array, the most - in the last.

	Any unused elements of array have to be always zero.
	Last uint64 in sequence (buffer[length - 1]) has to be always non-zero.

	On creation only highest segment of buffer is initialized to non-null value, and length is set to buffer_length -
	without memset(0) - for fast creation. So, big_number is created uninitialized.

	Definition of structure "unsigned_big_number" is doubled in assembler header (*.inc) file, and assembler routines
	use this structure. So, be careful.

	Structure "signed_big_number" will be used in C-code only, so it is not doubled in assembler header.
	It has two members:

	sign - can be: (-1) or (0) or (+1);
	value - stores corresponding unsigned_big_number.

	Structure "real_big_number" is not doubled in assembler header too.
	It has three members:

	sign - can be: (-1) or (0) or (+1);
	exponent - exponent of 2.
	mantissa - stores corresponding unsigned_big_number of mantissa.

	Functions that need high performance are realized in assembler module. extern "C" - for simple naming of functions,
	variables and others in object files (without prefixes/postfixes).

	With target of minimizing expensive calls to malloc() and free(), big numbers - local operands of functions
	are created on the special memory stack, that is passed to functions as parameter, and repassed to subsequent calls
	with the residue of length. Memory for this locals is allocated without calls to malloc() and free() at all.
*/




typedef struct {
	uint64 length;
	uint64 buffer_length;
	uint64 * buffer;
} unsigned_big_number;

typedef struct {
	int64 sign;
	unsigned_big_number * value;
} signed_big_number;

typedef struct {
	int64 sign;
	int64 exponent;
	unsigned_big_number * mantissa;
} real_big_number;




/*	This structure has to be identical to real_big_number, with exception of const qualifier.
	It is used for transmitting constant parameters in functions without copying buffer.
*/
typedef struct {
	int64 sign;
	int64 exponent;
	const unsigned_big_number * mantissa;
} const_real_big_number;




#define standard_buffer_length (8 * 1024 / sizeof(uint64))




/* Define this if you need performance profiling of routines for this module */
//#define BIG_NUMBERS_PERFORMANCE_PROFILING

#if defined(BIG_NUMBERS_PERFORMANCE_PROFILING)
	/* Set counters to zero */
	proc big_numbers_performance_initialize();
	/* total  - total interval of time_stamp_counter() */
	proc big_numbers_performance_print(const uint64 total);
#endif




unsigned_big_number * big_number_create_unsigned(const uint64 buffer_length = standard_buffer_length);
signed_big_number * big_number_create_signed(const uint64 buffer_length = standard_buffer_length);
real_big_number * big_number_create_real(const uint64 buffer_length = standard_buffer_length);

proc big_number_free(generic * number);

unsigned_big_number * big_number_create_unsigned(stack_structure * stack, const uint64 buffer_length = standard_buffer_length);
signed_big_number * big_number_create_signed(stack_structure * stack, const uint64 buffer_length = standard_buffer_length);
real_big_number * big_number_create_real(stack_structure * stack, const uint64 buffer_length = standard_buffer_length);

bool big_number_read(const wchar_t * path, unsigned_big_number * number);
bool big_number_write(const unsigned_big_number * number, const wchar_t * path);

bool big_number_copy(const unsigned_big_number * from, unsigned_big_number * to);
bool big_number_copy(const signed_big_number * from, signed_big_number * to);
bool big_number_copy(const real_big_number * from, real_big_number * to);

proc big_number_zero(signed_big_number * number);
proc big_number_zero(real_big_number * number);

proc big_number_set(unsigned_big_number * number, const uint64 value);
proc big_number_set(signed_big_number * number, const int64 sign, const uint64 value);
proc big_number_set(real_big_number * number, const int64 sign, const uint64 mantissa, const int64 exponent);

bool big_number_is_zero(const unsigned_big_number * number);
bool big_number_is_zero(const signed_big_number * number);
bool big_number_is_zero(const real_big_number * number);

bool big_number_is_one(const unsigned_big_number * number);




//**************************************************************************************************************************************************************************************************************************************
//************ SPECIAL REALIZATION *****************************************************************************************************************************************************************************************************
//**************************************************************************************************************************************************************************************************************************************

extern "C" proc big_number_zero(unsigned_big_number * number);

extern "C" proc big_number_squeeze_length(unsigned_big_number * number);
extern "C" uint64 big_number_bit_length(const unsigned_big_number * number);
extern "C" uint64 big_number_lowest_zero_bits_length(const unsigned_big_number * number);

extern "C" bool big_number_increment(unsigned_big_number * number);
extern "C" bool big_number_decrement(unsigned_big_number * number);

extern "C" bool big_number_add_to_offset(unsigned_big_number * number, const uint64 offset, const unsigned_big_number * add);

extern "C" bool big_number_subtract(unsigned_big_number * number, const unsigned_big_number * subtract);

extern "C" bool big_number_multiplicate_simple(const unsigned_big_number * first, const unsigned_big_number * second, unsigned_big_number * result);
extern "C" bool big_number_square(const unsigned_big_number * number, unsigned_big_number * result);

extern "C" bool big_number_shift_right(const unsigned_big_number * number, const uint64 shift, unsigned_big_number * result);
extern "C" bool big_number_shift_left(const unsigned_big_number * number, const uint64 shift, unsigned_big_number * result);

/* Sign of (first - second): (-1) or (0) or (+1) */
extern "C" int64 big_number_compare(const unsigned_big_number * first, const unsigned_big_number * second);

//**************************************************************************************************************************************************************************************************************************************
//************ SPECIAL REALIZATION - END ***********************************************************************************************************************************************************************************************
//**************************************************************************************************************************************************************************************************************************************




bool big_number_bit_value(const unsigned_big_number * number, const uint64 index, bool * value);

bool big_number_add(unsigned_big_number * number, const unsigned_big_number * add);
bool big_number_add(signed_big_number * number, const signed_big_number * add, stack_structure * stack);
bool big_number_add(real_big_number * number, const real_big_number * add, stack_structure * stack);

enum rounding_mode { rounding_greater, rounding_smaller, rounding_nearest };

/* precision - count of significant uint64's in mantissa */
bool big_number_squeeze_precision(real_big_number * number, const uint64 precision, const rounding_mode rounding, stack_structure * stack);

bool big_number_reciprocal(const real_big_number * number, real_big_number * reciprocal, stack_structure * stack);
bool big_number_floor(const real_big_number * number, unsigned_big_number * floor);

bool big_number_multiplicate(const unsigned_big_number * first, const unsigned_big_number * second, unsigned_big_number * result, stack_structure * stack);
bool big_number_multiplicate(const signed_big_number * first, const signed_big_number * second, signed_big_number * result, stack_structure * stack);
bool big_number_multiplicate(const real_big_number * first, const real_big_number * second, real_big_number * result, stack_structure * stack);

bool big_number_power_by_modulus(const unsigned_big_number * number, const unsigned_big_number * degree, const unsigned_big_number * modulus, const real_big_number * modulus_reciprocal, unsigned_big_number * result, stack_structure * stack);
bool big_number_power_by_modulus(const unsigned_big_number * number, const unsigned_big_number * degree, const unsigned_big_number * modulus, unsigned_big_number * result, stack_structure * stack);

/* Both quotient and remainder can be null - when you need only one of them */
bool big_number_divide(const unsigned_big_number * dividend, const unsigned_big_number * divider, const real_big_number * divider_reciprocal, unsigned_big_number * quotient, unsigned_big_number * residue, stack_structure * stack);
bool big_number_divide(const unsigned_big_number * dividend, const unsigned_big_number * divider, unsigned_big_number * quotient, unsigned_big_number * residue, stack_structure * stack);

/*	first > second
	Coefficients Bezout: greatest_common_divider(first, second) = first * first_bezu + second * second_bezu
	Any of output parameters can be null - if you don't need it.
*/
bool big_number_extended_euclid(const unsigned_big_number * first, const unsigned_big_number * second, unsigned_big_number * greatest_common_divider, signed_big_number * first_bezu, signed_big_number * second_bezu, stack_structure * stack);




/* Define this if you want to use debug routines for this module */
#define BIG_NUMBERS_DEBUG

#if defined(BIG_NUMBERS_DEBUG)
	proc big_number_print_sign(const signed_big_number * number);
	proc big_number_print_sign(const real_big_number * number);
	proc big_number_print_exponent(const real_big_number * number);

	proc big_number_print_binary(const unsigned_big_number * number);
	proc big_number_print_binary(const signed_big_number * number);
	proc big_number_print_binary(const real_big_number * number);

	proc big_number_print_hexadecimal(const unsigned_big_number * number);
	proc big_number_print_hexadecimal(const signed_big_number * number);
	proc big_number_print_hexadecimal(const real_big_number * number);
#endif
