#include <string.h>

#include ".\big.numbers.h"
#include ".\prime.numbers.h"
#include ".\random.big.numbers.h"
#include ".\errors.h"
#include ".\strings.h"
#include ".\files.h"
#include ".\memory.h"
#include ".\stack.h"
#include ".\rsa.h"




rsa_keys_set *
rsa_keys_allocate(){
	rsa_keys_set * result = (rsa_keys_set *)memory_allocate(sizeof(rsa_keys_set));
	if(!result){
		error_uint64("rsa_keys_allocate() - error in memory_allocate(sizeof(rsa_keys_set)). sizeof(rsa_keys_set) = ", sizeof(rsa_keys_set));
		return null;
	}

	memset(result, 0, sizeof(rsa_keys_set));

	return result;
}

proc
rsa_keys_free(rsa_keys_set * keys){
	if(!keys) return;

	big_number_free(keys->modulus);
	big_number_free(keys->public_exponent);
	big_number_free(keys->secret_exponent);

	big_number_free(keys->first_prime);
	big_number_free(keys->second_prime);
	big_number_free(keys->first_exponent);
	big_number_free(keys->second_exponent);
	big_number_free(keys->second_inverse);

	big_number_free(keys->modulus_reciprocal);
	big_number_free(keys->first_prime_reciprocal);
	big_number_free(keys->second_prime_reciprocal);

	memory_free
	(
		keys,	// generic * address
		true	// const bool erase
				// bool executing_of_error
	);
}

bool
rsa_runtime_additions_calculate(rsa_keys_set * keys){
	bool result = false;

	stack_structure * stack = null;

	do {
		uint64 stack_length = (uint64)(5000.0 + 1448.0 + 1.5 * 225 * (real64)keys->modulus->Length);

		stack = stack_create(stack_length);
		if(!stack) { error_uint64("rsa_runtime_additions_calculate() - error in stack_create(stack_length). stack_length = ", stack_length); break; }

		keys->modulus_reciprocal = big_number_create_real(keys->modulus->Length * 2 + 1);
		if(!keys->modulus_reciprocal) { error("rsa_runtime_additions_calculate() - error in big_number_create_real(keys->modulus_reciprocal)"); break; }

		const_real_big_number real_modulus;
		real_modulus.sign = (+1);
		real_modulus.exponent = 0;
		real_modulus.mantissa = keys->modulus;

		if(!big_number_reciprocal((real_big_number *)&real_modulus, keys->modulus_reciprocal, stack)) { error("rsa_runtime_additions_calculate() - error in big_number_reciprocal(real_modulus, keys->modulus_reciprocal)"); break; }

		keys->first_prime_reciprocal = big_number_create_real(keys->modulus->Length * 2 + 1);
		if(!keys->first_prime_reciprocal) { error("rsa_runtime_additions_calculate() - error in big_number_create_real(keys->first_prime_reciprocal)"); break; }

		const_real_big_number real_first_prime;
		real_first_prime.sign = (+1);
		real_first_prime.exponent = 0;
		real_first_prime.mantissa = keys->first_prime;

		if(!big_number_reciprocal((real_big_number *)&real_first_prime, keys->first_prime_reciprocal, stack)) { error("rsa_runtime_additions_calculate() - error in big_number_reciprocal(real_first_prime, keys->first_prime_reciprocal)"); break; }

		keys->second_prime_reciprocal = big_number_create_real(keys->modulus->Length * 2 + 1);
		if(!keys->second_prime_reciprocal) { error("rsa_runtime_additions_calculate() - error in big_number_create_real(keys->second_prime_reciprocal)"); break; }

		const_real_big_number real_second_prime;
		real_second_prime.sign = (+1);
		real_second_prime.exponent = 0;
		real_second_prime.mantissa = keys->second_prime;

		if(!big_number_reciprocal((real_big_number *)&real_second_prime, keys->second_prime_reciprocal, stack)) { error("rsa_runtime_additions_calculate() - error in big_number_reciprocal(real_second_prime, keys->second_prime_reciprocal)"); break; }

		result = true;
	} while(null);

	#if defined(STACK_PROFILING)
	error("******************************************************");
	error("rsa_runtime_additions_calculate() stack profiling:");
	error_uint64("keys->modulus->length = ", keys->modulus->length);
	error_uint64("stack->maximum = ", stack->maximum);
	error("******************************************************");
	#endif

	/*	----------
		 8 ;  1448
		16 ;  2472
		24 ;  4392
		32 ;  5672
		40 ;  8440
		47 ;  9784
		55 ; 11320
		63 ; 12856
		71 ; 15752
		79 ; 17416
	*/

	stack_free(stack);

	return result;
}

static
bool
rsa_keys_read_number(wchar_t * buffer, const uint buffer_length, const wchar_t * folder, const wchar_t * file, unsigned_big_number ** number){
	buffer[0] = 0;
	if(!wchar_t_append(buffer, buffer_length, folder)){
		error("rsa_keys_read_number() - error in wchar_t_append() - 1");
		return false;
	}
	if(!wchar_t_append(buffer, buffer_length, file)){
		error("rsa_keys_read_number() - error in wchar_t_append() - 2");
		return false;
	}

	uint64 Length;
	if(!file_get_length(buffer, &Length)){
		error("rsa_keys_read_number() - error in file_get_length(buffer, &length)");
		return false;
	}

	uint64 big_number_buffer_length = Length / sizeof(uint64);
	if(Length % sizeof(uint64)) big_number_buffer_length++;

	*number = big_number_create_unsigned(big_number_buffer_length);
	if(!*number){
		error_uint64("rsa_keys_read_number() - error in big_number_create_unsigned(big_number_buffer_length). big_number_buffer_length = ", big_number_buffer_length);
		return false;
	}

	if(!big_number_read(buffer, *number)){
		error(L"rsa_keys_read_number() - error in big_number_read(buffer, *number). buffer = \"", buffer, L"\"");
		return false;
	}

	return true;
}

rsa_keys_set *
rsa_keys_read(const wchar_t * folder){
	rsa_keys_set * result = null;
	rsa_keys_set * keys = null;
	wchar_t * buffer = null;

	do {
		uint buffer_length = wcslen(folder) + 20;
		buffer = (wchar_t *)memory_allocate(buffer_length * sizeof(wchar_t));
		if(!buffer){
			error("rsa_keys_read() - error in memory_allocate()");
			break;
		}

		keys = rsa_keys_allocate();
		if(!keys){
			error("rsa_keys_read() - error in rsa_keys_allocate()");
			break;
		}

		if(!rsa_keys_read_number(buffer, buffer_length, folder, L"modulus", &keys->modulus)){
			error("rsa_keys_read() - error in rsa_keys_read_number(buffer, buffer_length, folder, L\"modulus\", &keys->modulus)");
			break;
		}

		if(!rsa_keys_read_number(buffer, buffer_length, folder, L"public.exponent", &keys->public_exponent)){
			error("rsa_keys_read() - error in rsa_keys_read_number(buffer, buffer_length, folder, L\"public.exponent\", &keys->public_exponent)");
			break;
		}

		if(!rsa_keys_read_number(buffer, buffer_length, folder, L"secret.exponent", &keys->secret_exponent)){
			error("rsa_keys_read() - error in rsa_keys_read_number(buffer, buffer_length, folder, L\"secret.exponent\", &keys->secret_exponent)");
			break;
		}

		if(!rsa_keys_read_number(buffer, buffer_length, folder, L"first.prime", &keys->first_prime)){
			error("rsa_keys_read() - error in rsa_keys_read_number(buffer, buffer_length, folder, L\"first.prime\", &keys->first_prime)");
			break;
		}

		if(!rsa_keys_read_number(buffer, buffer_length, folder, L"second.prime", &keys->second_prime)){
			error("rsa_keys_read() - error in rsa_keys_read_number(buffer, buffer_length, folder, L\"second.prime\", &keys->second_prime)");
			break;
		}

		if(!rsa_keys_read_number(buffer, buffer_length, folder, L"first.exponent", &keys->first_exponent)){
			error("rsa_keys_read() - error in rsa_keys_read_number(buffer, buffer_length, folder, L\"first.exponent\", &keys->first_exponent)");
			break;
		}

		if(!rsa_keys_read_number(buffer, buffer_length, folder, L"second.exponent", &keys->second_exponent)){
			error("rsa_keys_read() - error in rsa_keys_read_number(buffer, buffer_length, folder, L\"second.exponent\", &keys->second_exponent)");
			break;
		}

		if(!rsa_keys_read_number(buffer, buffer_length, folder, L"second.inverse", &keys->second_inverse)){
			error("rsa_keys_read() - error in rsa_keys_read_number(buffer, buffer_length, folder, L\"second.inverse\", &keys->second_inverse)");
			break;
		}

		/* Run-time additions for fast calculation */
		if(!rsa_runtime_additions_calculate(keys)){
			error("rsa_keys_read() - error in rsa_runtime_additions_calculate(keys)");
			break;
		}

		result = keys;
	} while(null);

	if(!result) rsa_keys_free(keys);

	memory_free
	(
		buffer,		// generic * address
		true		// const bool erase
					// bool executing_of_error
	);

	return result;
}

static
bool
rsa_keys_write_number(wchar_t * buffer, const uint buffer_length, const unsigned_big_number * number, const wchar_t * folder, const wchar_t * file){
	buffer[0] = 0;
	if(!wchar_t_append(buffer, buffer_length, folder)){
		error("rsa_keys_write_number() - error in wchar_t_append() - 1");
		return false;
	}
	if(!wchar_t_append(buffer, buffer_length, file)){
		error("rsa_keys_write_number() - error in wchar_t_append() - 2");
		return false;
	}

	if(!big_number_write(number, buffer)){
		error(L"rsa_keys_write_number() - error in big_number_write(number, buffer). buffer = \"", buffer, L"\"");
		return false;
	}

	return true;
}

bool
rsa_keys_write(const rsa_keys_set * keys, const wchar_t * folder){
	bool result = false;

	wchar_t * buffer = null;

	do {
		uint buffer_length = wcslen(folder) + 20;
		buffer = (wchar_t *)memory_allocate(buffer_length * sizeof(wchar_t));
		if(!buffer){
			error("rsa_keys_write() - error in memory_allocate()");
			break;
		}

		if(!rsa_keys_write_number(buffer, buffer_length, keys->modulus, folder, L"modulus")){
			error("rsa_keys_write() - error in rsa_keys_write_number(buffer, buffer_length, keys->modulus, folder, L\"modulus\")");
			break;
		}

		if(!rsa_keys_write_number(buffer, buffer_length, keys->public_exponent, folder, L"public.exponent")){
			error("rsa_keys_write() - error in rsa_keys_write_number(buffer, buffer_length, keys->public_exponent, folder, L\"public.exponent\")");
			break;
		}

		if(!rsa_keys_write_number(buffer, buffer_length, keys->secret_exponent, folder, L"secret.exponent")){
			error("rsa_keys_write() - error in rsa_keys_write_number(buffer, buffer_length, keys->secret_exponent, folder, L\"secret.exponent\")");
			break;
		}

		if(!rsa_keys_write_number(buffer, buffer_length, keys->first_prime, folder, L"first.prime")){
			error("rsa_keys_write() - error in rsa_keys_write_number(buffer, buffer_length, keys->first_prime, folder, L\"first.prime\")");
			break;
		}

		if(!rsa_keys_write_number(buffer, buffer_length, keys->second_prime, folder, L"second.prime")){
			error("rsa_keys_write() - error in rsa_keys_write_number(buffer, buffer_length, keys->second_prime, folder, L\"second.prime\")");
			break;
		}

		if(!rsa_keys_write_number(buffer, buffer_length, keys->first_exponent, folder, L"first.exponent")){
			error("rsa_keys_write() - error in rsa_keys_write_number(buffer, buffer_length, keys->first_exponent, folder, L\"first.exponent\")");
			break;
		}

		if(!rsa_keys_write_number(buffer, buffer_length, keys->second_exponent, folder, L"second.exponent")){
			error("rsa_keys_write() - error in rsa_keys_write_number(buffer, buffer_length, keys->second_exponent, folder, L\"second.exponent\")");
			break;
		}

		if(!rsa_keys_write_number(buffer, buffer_length, keys->second_inverse, folder, L"second.inverse")){
			error("rsa_keys_write() - error in rsa_keys_write_number(buffer, buffer_length, keys->second_inverse, folder, L\"second.inverse\")");
			break;
		}

		result = true;

	} while(null);




	memory_free
	(
		buffer,		// generic * address
		true		// const bool erase
					// bool executing_of_error
	);




	return result;
}

static
bool
rsa_generate_random_prime(unsigned_big_number * number, const uint64 number_length_in_bits, const byte * truly, const uint truly_length_in_bytes, stack_structure * stack){
	if(big_number_is_zero(number)){
		if(!random_big_number_generate(number, number_length_in_bits, truly, truly_length_in_bytes)) { error("rsa_generate_random_prime() - error in random_big_number_generate(number, number_length_in_bits, truly, truly_length_in_bytes)"); return false; }
	}
	else {
		if(!big_number_increment(number)) { error("rsa_generate_random_prime() - error in big_number_increment(number)"); return false; }
	}

	if(!prime_number_reach(number, stack)) { error("rsa_generate_random_prime() - error in prime_number_reach(number, stack)"); return false; }

	return true;
}

/* Primes from Ferma numbers */
static
const
uint64
ferma_primes[] = {
	ferma_four_constant,
	257,
	17
};

static
bool
rsa_choose_public_exponent(unsigned_big_number * public_exponent, const unsigned_big_number * lambda){
	for(uint64 i = 0; i < sizeof(ferma_primes) / sizeof(uint64); i++){
		big_number_set(public_exponent, ferma_primes[i]);
		if(big_number_compare(public_exponent, lambda) < 0) return true;
	}

	error("rsa_choose_public_exponent() - lambda <= 17");
	return false;
}

rsa_keys_set *
rsa_generate_keys(const uint32 length_in_bits, const byte * truly, const uint truly_length_in_bytes){
	if(length_in_bits < 7) {
		error_uint64("rsa_generate_keys() - key length is too small; length_in_bits = ", length_in_bits);
		return null;
	}

	rsa_keys_set * result = null;

	stack_structure * stack = null;

	rsa_keys_set * keys = null;

	do {
		uint64 stack_length = (uint64)(5000.0 + 3904.0 + 1.5 * 6.608 * (real64)length_in_bits);

		stack = stack_create(stack_length);
		if(!stack) { error_uint64("rsa_generate_keys() - error in stack_create(stack_length). stack_length = ", stack_length); break; }

		keys = rsa_keys_allocate();
		if(!keys) { error("rsa_generate_keys() - error in rsa_keys_allocate()"); break; }

		uint32 second_prime_length = (length_in_bits + 2) / 2;
		uint32 first_prime_length = (length_in_bits + 2) - second_prime_length;

		byte random_byte = 0x80;
		if(  4 < truly_length_in_bytes) random_byte ^= truly[  4];
		if( 12 < truly_length_in_bytes) random_byte ^= truly[ 12];
		if( 21 < truly_length_in_bytes) random_byte ^= truly[ 21];
		if( 29 < truly_length_in_bytes) random_byte ^= truly[ 29];
		if( 55 < truly_length_in_bytes) random_byte ^= truly[ 55];
		if( 84 < truly_length_in_bytes) random_byte ^= truly[ 84];
		if(117 < truly_length_in_bytes) random_byte ^= truly[117];
		if(182 < truly_length_in_bytes) random_byte ^= truly[182];
		if(244 < truly_length_in_bytes) random_byte ^= truly[244];
		if(325 < truly_length_in_bytes) random_byte ^= truly[325];
		if(444 < truly_length_in_bytes) random_byte ^= truly[444];

		/* little difference in length of primes - up to 1.5% */
		uint32 delta = ((first_prime_length / 75) * random_byte) / 0xFF;
		if(delta == 0) delta = 1;

		first_prime_length += delta;
		second_prime_length -= delta;

		uint64 reciprocal_length = first_prime_length / (sizeof(uint64) * 8);
		if(first_prime_length % (sizeof(uint64) * 8)) reciprocal_length++;
		reciprocal_length++;

		if(!prime_numbers_initialize(reciprocal_length)) { error_uint64("rsa_generate_keys() - error in prime_numbers_initialize(reciprocal_length). reciprocal_length = ", reciprocal_length); break; }

		const uint first_prime_truly_length = truly_length_in_bytes / 2;
		const byte * first_prime_truly = truly;
		const uint second_prime_truly_length = truly_length_in_bytes - first_prime_truly_length;
		const byte * second_prime_truly = truly + first_prime_truly_length;

		uint64 prime_length = first_prime_length / (sizeof(uint64) * 8);
		if(first_prime_length % (sizeof(uint64) * 8)) prime_length++;

		keys->first_prime = big_number_create_unsigned(prime_length + 2);
		if(!keys->first_prime) { error("rsa_generate_keys() - error in big_number_create_unsigned(keys->first_prime)"); break; }
		keys->second_prime = big_number_create_unsigned(keys->first_prime->buffer_length);
		if(!keys->second_prime) { error("rsa_generate_keys() - error in big_number_create_unsigned(keys->second_prime)"); break; }

		big_number_zero(keys->first_prime);
		if(!rsa_generate_random_prime(keys->first_prime, first_prime_length, first_prime_truly, first_prime_truly_length, stack)) { error("rsa_generate_keys() - error in rsa_generate_random_prime(keys->first_prime, first_prime_length, first_prime_random, first_prime_random_length, stack) - 1"); break; }

		unsigned_big_number * first_prime_minus_one = big_number_create_unsigned(stack, keys->first_prime->Length);
		if(!first_prime_minus_one) { error("rsa_generate_keys() - error in big_number_create_unsigned(first_prime_minus_one, stack)"); break; }

		if(!big_number_copy(keys->first_prime, first_prime_minus_one)) { error("rsa_generate_keys() - error in big_number_copy(keys->first_prime, first_prime_minus_one) - 1"); break; }
		if(!big_number_decrement(first_prime_minus_one)) { error("rsa_generate_keys() - error in big_number_decrement(first_prime_minus_one) - 1"); break; }

		unsigned_big_number * second_prime_minus_one = big_number_create_unsigned(stack, keys->first_prime->Length + 4);
		if(!second_prime_minus_one) { error("rsa_generate_keys() - error in big_number_create_unsigned(second_prime_minus_one, stack)"); break; }

		keys->public_exponent = big_number_create_unsigned(1);
		if(!keys->public_exponent) { error("rsa_generate_keys() - error in big_number_create_unsigned(keys->public_exponent)"); break; }

		unsigned_big_number * operand = big_number_create_unsigned(stack, keys->first_prime->Length * 2 + 32);
		if(!operand) { error("rsa_generate_keys() - error in big_number_create_unsigned(operand, stack)"); break; }
		unsigned_big_number * greatest_common_divider = big_number_create_unsigned(stack, keys->first_prime->Length + 4);
		if(!greatest_common_divider) { error("rsa_generate_keys() - error in big_number_create_unsigned(greatest_common_divider, stack)"); break; }
		unsigned_big_number * lambda = big_number_create_unsigned(stack, operand->buffer_length);
		if(!lambda) { error("rsa_generate_keys() - error in big_number_create_unsigned(lambda, stack)"); break; }

		big_number_zero(keys->second_prime);

		bool nested_break = false;
		while(true){
			if(!rsa_generate_random_prime(keys->second_prime, second_prime_length, second_prime_truly, second_prime_truly_length, stack)) { error("rsa_generate_keys() - error in rsa_generate_random_prime(keys->second_prime, second_prime_length, second_prime_random, second_prime_random_length, stack)"); nested_break = true; break; }
			if(!big_number_copy(keys->second_prime, second_prime_minus_one)) { error("rsa_generate_keys() - error in big_number_copy(keys->second_prime, second_prime_minus_one)"); nested_break = true; break; }
			if(!big_number_decrement(second_prime_minus_one)) { error("rsa_generate_keys() - error in big_number_decrement(second_prime_minus_one)"); nested_break = true; break; }

			/* lambda = (first_prime - 1) * (second_prime - 1) / GCD of them */
			if(!big_number_multiplicate(first_prime_minus_one, second_prime_minus_one, operand, stack)) { error("rsa_generate_keys() - error in big_number_multiplicate(first_prime_minus_one, second_prime_minus_one, operand, stack)"); nested_break = true; break; }
			if(!big_number_extended_euclid(first_prime_minus_one, second_prime_minus_one, greatest_common_divider, null, null, stack)) { error("rsa_generate_keys() - error in big_number_extended_euclid(first_prime_minus_one, second_prime_minus_one, greatest_common_divider, null, null, stack)"); nested_break = true; break; }
			if(!big_number_divide(operand, greatest_common_divider, lambda, null, stack)) { error("rsa_generate_keys() - error in big_number_divide(operand, greatest_common_divider, lambda, null, stack)"); nested_break = true; break; }

			if(!rsa_choose_public_exponent(keys->public_exponent, lambda)) { error("rsa_generate_keys() - error in rsa_choose_public_exponent()"); nested_break = true; break; }

			/* Are (first_prime - 1) and public_exponent coprime? If not - lambda can not be coprime with ANY second_prime - we get infinite cycle */
			if(!big_number_divide(first_prime_minus_one, keys->public_exponent, null, operand, stack)) { error("rsa_generate_keys() - error in big_number_divide(first_prime_minus_one, keys->public_exponent, null, operand, stack)"); nested_break = true; break; }
			if(big_number_is_zero(operand)){
				if(!rsa_generate_random_prime(keys->first_prime, first_prime_length, first_prime_truly, first_prime_truly_length, stack)) { error("rsa_generate_keys() - error in rsa_generate_random_prime(keys->first_prime, first_prime_length, first_prime_random, first_prime_random_length, stack) - 2"); break; }
				if(!big_number_copy(keys->first_prime, first_prime_minus_one)) { error("rsa_generate_keys() - error in big_number_copy(keys->first_prime, first_prime_minus_one) - 2"); break; }
				if(!big_number_decrement(first_prime_minus_one)) { error("rsa_generate_keys() - error in big_number_decrement(first_prime_minus_one) - 2"); break; }
				continue;
			}

			/* Are lambda and public_exponent coprime? */
			if(!big_number_divide(lambda, keys->public_exponent, null, operand, stack)) { error("rsa_generate_keys() - error in big_number_divide(lambda, keys->public_exponent, null, operand, stack)"); nested_break = true; break; }
			if(!big_number_is_zero(operand)) break;
		}
		if(nested_break) break;

		signed_big_number * second_bezu = big_number_create_signed(stack, lambda->buffer_length);
		if(!second_bezu) { error("rsa_generate_keys() - error in big_number_create_signed(second_bezu, stack)"); break; }

		if(!big_number_extended_euclid(lambda, keys->public_exponent, null, null, second_bezu, stack)) { error("rsa_generate_keys() - error in big_number_extended_euclid(lambda, keys->public_exponent, null, null, second_bezu, stack))"); break; }
		if(second_bezu->sign < 0){
			signed_big_number signed_lambda;
			signed_lambda.value = lambda;
			signed_lambda.sign = (+1);
			if(!big_number_add(second_bezu, &signed_lambda, stack)) { error("rsa_generate_keys() - error in big_number_add(second_bezu, signed_lambda, stack))"); break; }
		}

		keys->secret_exponent = big_number_create_unsigned(second_bezu->value->Length);
		if(!keys->secret_exponent) { error("rsa_generate_keys() - error in big_number_create_unsigned(keys->secret_exponent)"); break; }

		if(!big_number_copy(second_bezu->value, keys->secret_exponent)) { error("rsa_generate_keys() - error in big_number_copy(second_bezu, keys->secret_exponent)"); break; }

		keys->modulus = big_number_create_unsigned(keys->first_prime->Length + keys->second_prime->Length);
		if(!keys->modulus) { error("rsa_generate_keys() - error in big_number_create_unsigned(keys->modulus)"); break; }

		if(!big_number_multiplicate(keys->first_prime, keys->second_prime, keys->modulus, stack)) { error("rsa_generate_keys() - error in big_number_multiplicate(keys->first_prime, keys->second_prime, keys->modulus, stack)"); break; }

		/* Additions for chinese remainder algorithm */

		keys->first_exponent = big_number_create_unsigned(first_prime_minus_one->Length);
		if(!keys->first_exponent) { error("rsa_generate_keys() - error in big_number_create_unsigned(keys->first_exponent)"); break; }
		keys->second_exponent = big_number_create_unsigned(second_prime_minus_one->Length);
		if(!keys->second_exponent) { error("rsa_generate_keys() - error in big_number_create_unsigned(keys->second_exponent)"); break; }

		if(!big_number_divide(keys->secret_exponent, first_prime_minus_one, null, keys->first_exponent, stack)) { error("rsa_generate_keys() - error in big_number_divide(keys->secret_exponent, first_prime_minus_one, null, keys->first_exponent, stack)"); break; }
		if(!big_number_divide(keys->secret_exponent, second_prime_minus_one, null, keys->second_exponent, stack)) { error("rsa_generate_keys() - error in big_number_divide(keys->secret_exponent, second_prime_minus_one, null, keys->second_exponent, stack)"); break; }

		if(!big_number_extended_euclid(keys->first_prime, keys->second_prime, null, null, second_bezu, stack)) { error("rsa_generate_keys() - error in big_number_extended_euclid(keys->first_prime, keys->second_prime, null, null, second_bezu, stack)"); break; }
		if(second_bezu->sign < 0){
			signed_big_number signed_first_prime;
			signed_first_prime.value = keys->first_prime;
			signed_first_prime.sign = (+1);
			if(!big_number_add(second_bezu, &signed_first_prime, stack)) { error("rsa_generate_keys() - error in big_number_add(second_bezu, signed_first_prime, stack)"); break; }
		}

		keys->second_inverse = big_number_create_unsigned(second_bezu->value->Length);
		if(!keys->second_inverse) { error("rsa_generate_keys() - error in big_number_create_unsigned(keys->second_inverse)"); break; }

		if(!big_number_copy(second_bezu->value, keys->second_inverse)) { error("rsa_generate_keys() - error in big_number_copy(second_bezu, keys->second_inverse)"); break; }

		/* Run-time additions for fast calculation */
		if(!rsa_runtime_additions_calculate(keys)) { error("rsa_generate_keys() - error in rsa_runtime_additions_calculate(keys)"); break; }

		result = keys;
	} while(null);

	if(!result) rsa_keys_free(keys);

	prime_numbers_release();

	#if defined(STACK_PROFILING)
	error("******************************************************");
	error("rsa_generate_keys() stack profiling:");
	error_uint64("length_in_bits = ", length_in_bits);
	error_uint64("stack->maximum = ", stack->maximum);
	error("******************************************************");
	#endif

	/*	------------
		 500 ;  3904
		1000 ;  5600
		1500 ;  7296
		2000 ;  8992
		2500 ; 11536
		3000 ; 13280
		3500 ; 15168
		4000 ; 17056
		4500 ; 18944
		5000 ; 22248
	*/

	stack_free(stack);

	return result;
}

bool
rsa_encrypt(const unsigned_big_number * message, const unsigned_big_number * public_exponent, const unsigned_big_number * modulus, const real_big_number * modulus_reciprocal, unsigned_big_number * encrypted, stack_structure * stack){
	if(big_number_compare(message, modulus) >= 0){
		error("rsa_encrypt() - message >= modulus - can not be");
		return false;
	}

	if(encrypted->buffer_length < modulus->Length){
		error("rsa_encrypt() - buffer of encrypted can be not enough to contain residue of dividing on modulus");
		return false;
	}

	bool result = false;

	do {
		if(!big_number_power_by_modulus(message, public_exponent, modulus, modulus_reciprocal, encrypted, stack)) { error("rsa_encrypt(public_exponent, reciprocal) - error in big_number_power_by_modulus(message, public_exponent, modulus, modulus_reciprocal, encrypted, stack_frame)"); break; }

		result = true;
	} while(null);

	return result;
}

bool
rsa_encrypt(const unsigned_big_number * message, const unsigned_big_number * public_exponent, const unsigned_big_number * modulus, unsigned_big_number * encrypted){
	bool result = false;

	stack_structure * stack = null;

	real_big_number * modulus_reciprocal = null;

	do {
		uint64 stack_length = (uint64)(5000.0 + 1448.0 + 1.5 * 280.8 * (real64)modulus->Length);

		stack = stack_create(stack_length);
		if(!stack) { error_uint64("rsa_encrypt(public_exponent) - error in stack_create(stack_length). stack_length = ", stack_length); break; }

		modulus_reciprocal = big_number_create_real(greater(modulus->Length, message->Length) * 2 + 1);
		if(!modulus_reciprocal) break;

		const_real_big_number real_modulus;
		real_modulus.sign = (+1);
		real_modulus.exponent = 0;
		real_modulus.mantissa = modulus;

		if(!big_number_reciprocal((real_big_number *)&real_modulus, modulus_reciprocal, stack)) { error("rsa_encrypt(public_exponent) - error in big_number_reciprocal()"); break; }
		if(!rsa_encrypt(message, public_exponent, modulus, modulus_reciprocal, encrypted, stack)) { error("rsa_encrypt(public_exponent) - error in rsa_encrypt(public_exponent, reciprocal)"); break; }

		result = true;
	} while(null);

	#if defined(STACK_PROFILING)
	error("******************************************************");
	error("rsa_encrypt() stack profiling:");
	error_uint64("modulus->length = ", modulus->length);
	error_uint64("stack->maximum = ", stack->maximum);
	error("******************************************************");
	#endif

	/*	----------
		 8 ;  1448
		16 ;  2472
		24 ;  5160
		32 ;  6760
		40 ;  9848
		47 ; 11504
		55 ; 13352
		63 ; 15216
		71 ; 18400
		79 ; 20368
		86 ; 22128
	*/

	stack_free(stack);

	big_number_free(modulus_reciprocal);

	return result;
}

bool
rsa_decrypt(const unsigned_big_number * encrypted, const rsa_keys_set * keys, unsigned_big_number * decrypted){
	if(big_number_compare(encrypted, keys->modulus) >= 0){
		error("rsa_decrypt() - encrypted >= keys->modulus - can not be");
		return false;
	}

	if(decrypted->buffer_length < keys->modulus->Length){
		error("rsa_decrypt() - buffer of decrypted can be not enough to contain residue of dividing on modulus");
		return false;
	}

	bool result = false;

	stack_structure * stack = null;

	do {
		uint64 stack_length = (uint64)(5000.0 + 1616.0 + 1.5 * 291.7 * (real64)keys->modulus->Length);

		stack = stack_create(stack_length);
		if(!stack) { error_uint64("rsa_decrypt() - error in stack_create(stack_length). stack_length = ", stack_length); break; }

		unsigned_big_number * first_result = big_number_create_unsigned(stack, keys->first_prime->Length + 1);
		if(!first_result) { error("rsa_decrypt() - error in big_number_create_unsigned(first_result, stack)"); break; }
		unsigned_big_number * second_result = big_number_create_unsigned(stack, keys->second_prime->Length);
		if(!second_result) { error("rsa_decrypt() - error in big_number_create_unsigned(second_result, stack)"); break; }
		unsigned_big_number * first_operand = big_number_create_unsigned(stack, first_result->buffer_length + keys->second_inverse->Length);
		if(!first_operand) { error("rsa_decrypt() - error in big_number_create_unsigned(first_operand, stack)"); break; }
		unsigned_big_number * second_operand = big_number_create_unsigned(stack, keys->first_prime->Length);
		if(!second_operand) { error("rsa_decrypt() - error in big_number_create_unsigned(second_operand, stack)"); break; }
		unsigned_big_number * third_operand = big_number_create_unsigned(stack, keys->modulus->Length + 1);
		if(!third_operand) { error("rsa_decrypt() - error in big_number_create_unsigned(third_operand, stack)"); break; }

		/* Chinese remainder algorithm */

		if(!big_number_power_by_modulus(encrypted, keys->first_exponent, keys->first_prime, keys->first_prime_reciprocal, first_result, stack)) { error("rsa_decrypt() - error in big_number_power_by_modulus(encrypted, keys->first_exponent, keys->first_prime, keys->first_prime_reciprocal, first_result, stack)"); break; }
		if(!big_number_power_by_modulus(encrypted, keys->second_exponent, keys->second_prime, keys->second_prime_reciprocal, second_result, stack)) { error("rsa_decrypt() - error in big_number_power_by_modulus(encrypted, keys->second_exponent, keys->second_prime, keys->second_prime_reciprocal, second_result, stack)"); break; }

		if(big_number_compare(first_result, second_result) < 0){
			if(!big_number_add(first_result, keys->first_prime)) { error("rsa_decrypt() - error in big_number_add(first_result, keys->first_prime)"); break; }
		}

		if(!big_number_subtract(first_result, second_result)) { error("rsa_decrypt() - error in big_number_subtract(first_result, second_result)"); break; }
		if(!big_number_multiplicate(first_result, keys->second_inverse, first_operand, stack)) { error("rsa_decrypt() - error in big_number_multiplicate(first_result, keys->second_inverse, first_operand, stack)"); break; }
		if(!big_number_divide(first_operand, keys->first_prime, keys->first_prime_reciprocal, null, second_operand, stack)) { error("rsa_decrypt() - error in big_number_divide(first_operand, keys->first_prime, keys->first_prime_reciprocal, null, second_operand, stack)"); break; }
		if(!big_number_multiplicate(second_operand, keys->second_prime, third_operand, stack)) { error("rsa_decrypt() - error in big_number_multiplicate(second_operand, keys->second_prime, third_operand, stack)"); break; }
		if(!big_number_add(third_operand, second_result)) { error("rsa_decrypt() - error in big_number_add(third_operand, second_result)"); break; }
		if(!big_number_divide(third_operand, keys->modulus, keys->modulus_reciprocal, null, decrypted, stack)) { error("rsa_decrypt() - error in big_number_divide(third_operand, keys->modulus, keys->modulus_reciprocal, null, decrypted, stack)"); break; }

		result = true;
	} while(null);

	#if defined(STACK_PROFILING)
	error("******************************************************");
	error("rsa_decrypt() stack profiling:");
	error_uint64("keys->modulus->length = ", keys->modulus->length);
	error_uint64("stack->maximum = ", stack->maximum);
	error("******************************************************");
	#endif

	/*	----------
		 8 ;  1616
		16 ;  2896
		24 ;  5880
		32 ;  7672
		40 ; 10952
		47 ; 12784
		55 ; 14840
		63 ; 16880
		71 ; 20264
		79 ; 22432
		86 ; 24368
	*/

	stack_free(stack);

	return result;
}
