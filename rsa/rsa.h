#pragma once

#include "..\..\common\generic.h"
#include "..\big.numbers\big.numbers.h"




typedef struct {
	unsigned_big_number * modulus;
	unsigned_big_number * public_exponent;
	unsigned_big_number * secret_exponent;

	/* Additions for chinese remainder algorithm */
	unsigned_big_number * first_prime;
	unsigned_big_number * second_prime;
	unsigned_big_number * first_exponent;
	unsigned_big_number * second_exponent;
	unsigned_big_number * second_inverse;

	/* Run-time additions for fast calculation */
	real_big_number * modulus_reciprocal;
	real_big_number * first_prime_reciprocal;
	real_big_number * second_prime_reciprocal;
} rsa_keys_set;




proc rsa_keys_free(rsa_keys_set * keys);

#define ferma_four_constant (65537)

/* folder - with slash */
rsa_keys_set * rsa_keys_read(const wchar_t * folder);
bool rsa_keys_write(const rsa_keys_set * keys, const wchar_t * folder);

/*	length - guarantee length of modulus in bits (can be one bit longer)
	random - buffer with truly random input (primes are direct copy of it)
	random_length - has to be enough to copy two independent primes from it (half and half)
*/
rsa_keys_set * rsa_generate_keys(const uint32 length_in_bits, const byte * truly, const uint truly_length_in_bytes);

bool rsa_encrypt(const unsigned_big_number * message, const unsigned_big_number * public_exponent, const unsigned_big_number * modulus, const real_big_number * modulus_reciprocal, unsigned_big_number * encrypted, stack_structure * stack);
bool rsa_encrypt(const unsigned_big_number * message, const unsigned_big_number * public_exponent, const unsigned_big_number * modulus, unsigned_big_number * encrypted);

bool rsa_decrypt(const unsigned_big_number * encrypted, const rsa_keys_set * keys, unsigned_big_number * decrypted);
