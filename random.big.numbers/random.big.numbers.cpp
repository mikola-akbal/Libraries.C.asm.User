#include <string.h>

#include "..\..\common\generic.h"
#include "..\big.numbers\big.numbers.h"
#include "..\random\random.h"
#include "..\errors\errors.h"

bool
random_big_number_generate(unsigned_big_number * number, const uint64 number_length_in_bits, const byte * truly, const uint64 truly_length_in_bytes){
	big_number_zero(number);

	if(number_length_in_bits == 0) return true;

	uint64 number_length_in_bytes = number_length_in_bits / 8;
	if(number_length_in_bits % 8) number_length_in_bytes++;

	if(number_length_in_bytes > number->buffer_length * sizeof(uint64)){
		error_uint64("random_big_number_generate() - desired length is longer then big number buffer can contain. number_length_in_bits = ", number_length_in_bits);
		error_uint64("random_big_number_generate() - number->buffer_length = ", number->buffer_length);
		return false;
	}

	if(truly){
		if(number_length_in_bytes > truly_length_in_bytes){
			error_uint64("random_big_number_generate() - desired length is longer then truly buffer. number_length_in_bytes = ", number_length_in_bytes);
			error_uint64("random_big_number_generate() - truly_length_in_bytes = ", truly_length_in_bytes);
			return false;
		}
	}

	uint64 count_of_uint64 = number_length_in_bytes / sizeof(uint64);
	if(number_length_in_bytes % sizeof(uint64)) count_of_uint64++;

	for(uint64 index = 0; index < count_of_uint64; index++){
		uint64 value = random();

		if(index == count_of_uint64 - 1){
			uint64 count_of_bytes_in_last_segment = number_length_in_bytes % sizeof(uint64);
			if(count_of_bytes_in_last_segment == 0) count_of_bytes_in_last_segment = sizeof(uint64);
			for(uint64 i = 0; i < count_of_bytes_in_last_segment; i++){
				*((byte *)number->buffer + index * sizeof(uint64) + i) = *((byte *)&value + i);
				if(truly) *((byte *)number->buffer + index * sizeof(uint64) + i) ^= *(truly + index * sizeof(uint64) + i);
			}
		}
		else {
			*((uint64 *)number->buffer + index) = value;
			if(truly) *((uint64 *)number->buffer + index) ^= *((uint64 *)truly + index);
		}
	}

	uint64 bits_in_last_byte = number_length_in_bits % 8;
	uint64 complement_offset = 8 - bits_in_last_byte;

	if(bits_in_last_byte){
		byte mask = 0xFF;
		mask >>= complement_offset;
		*((byte *)number->buffer + number_length_in_bytes - 1) &= mask;
	}

	byte one = 1;
	if(bits_in_last_byte == 0) bits_in_last_byte = 8;
	one <<= bits_in_last_byte - 1;
	*((byte *)number->buffer + number_length_in_bytes - 1) |= one;

	number->length = number_length_in_bytes / sizeof(uint64);
	if(number_length_in_bytes % sizeof(uint64)) number->length++;

	return true;
}
