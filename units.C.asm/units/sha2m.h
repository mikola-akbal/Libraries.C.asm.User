#pragma once

#include "..\..\common\generic.h"

/*	SHA2M - Secure Hash Algorithm 2 Modified (or M)

	Based on permutations of SHA2-256, with sponge.

	Hash length is 64 bytes.

	If Intel SHA Extension is present in the processor, it is used to improve performance
	of calculations.
*/

#define sha2m_length (64)

/*	Algorithm:

	Message is splitted on chunks with length 64 bytes. Last chunk can be less then 64 bytes.
	Chunks are processed in natural order.

			   chunk    chunk    chunk    chunk   chunk
	message: |--------|--------|--------|--------|--|
			     64       64       64       64    16

	"state" is 12 * 16 = 192 bytes. On begin, it is initialized to zero.
	It can be in memory or in XMM registers.

	xmm:    01 02 03 04 05 06 07 08 09 10 11 12
	state: |--|--|--|--|--|--|--|--|--|--|--|--|

	Message length in bits (!) - for possible future compatibility - is placed to low 8 bytes of xmm12
	as uint64 little-endian before processing of chunks.

	xmm12: |-----------|-----------|
	       ^           ^
	       |-----------|
	        length_area

	Next chunk is XOR-ed to "xor_area" of "state" - low 4 * 16 = 64 bytes.
	If chunk is less then 64 bytes (last chunk), it is XOR-ed to the begin
	of "xor_area".

	xmm:    01 02 03 04 05 06 07 08 09 10 11 12
	state: |--|--|--|--|--|--|--|--|--|--|--|--|
	       ^           ^
	       |-----------|
		     xor_area

	If message is empty (length == 0) - there is no chunks processing.

	Next step - 64 bytes of "xor_area" are expanded to 256 bytes of "schedule" -
	identical to SHA2-256 expansion. schedule == uint32 round_keys[64].

	           xor_area                        schedule
	          |--------|    =>    |--------------------------------|
	           64 bytes                       256 bytes

	Permutation primitive - with target of fast calculation - is instruction "sha256rnds2"
	from Intel SHA Extension. If processor has it, it uses this instruction. If not - uses
	equivalent realization in C or assembler.

	This instruction realizes 2 rounds of SHA2-256 permutation cycle.
	It takes working variables ABEF in first XMM operand, and CDGH in second operand.
	XMM0 is implicit operand, low half of it - 8 bytes - must be filled with sum of round
	key and round constant for these two rounds. SHA2M doesn't use round constants, it places
	in XMM0 round keys only.

	sha256rnds2 xmm1, xmm2, <xmm0>

	Order, according to instruction "sha256rnds2", is following:

	bits:      low         high           bits:      low         high
	xmm1:     |---|---|---|---|           xmm2:     |---|---|---|---|
	variable:   H   G   D   C             variable:   F   E   B   A

	"working_area" - low 32 bytes of "state" - is the most permutative part of state,
	equivalent of working variables ABCDEFGH that are state in SHA2-256 cycle.

	xmm:    01 02 03 04 05 06 07 08 09 10 11 12
	state: |--|--|--|--|--|--|--|--|--|--|--|--|
	       ^     ^
	       |-----|
		 working_area

	SHA2M looks on instruction "sha256rnds2" like on a solid permutation function,
	that accepts as arguments 16 bytes in xmm1, 16 bytes in xmm2 and 8 bytes in xmm0.
	Result is placed to 16 bytes of xmm1.

	This function is applied to state in following order.
	Direction "<-" means that xmm-destination is "acceptor" - first argument of "sha256rnds2" -
	that is changed by this instruction. For example, "xmm3 <- xmm1" means call "sha256rnds2 xmm3, xmm1, xmm0".
	xmm-source has greater influence on permutation than xmm-destination.

	xmm0 = round keys 0,1
	xmm3 <- xmm1
	xmm2 <- xmm3

	xmm0 = round keys 2,3
	xmm4 <- xmm2
	xmm1 <- xmm4

	xmm0 = round keys 4,5
	xmm5 <- xmm1
	xmm2 <- xmm5

	.
	.
	.

	xmm0 = following pair of round keys from schedule
	one of xmm3...xmm12 in order: 3,4,5,6,7,8,9,10,11,12 cyclic - after xmm12 it goes to xmm3 again <- xmm1 or xmm2
	another xmm from pair xmm1, xmm2 <- the same xmm3...xmm12

	.
	.
	.

	Pair xmm1,xmm2 is the most permutative, it's like working variables in SHA2-256. We make the same count of permutations
	with it to be sure that SHA2M is exactly better. In SHA2-256 pair xmm1,xmm2 is changed by one call to "sha256rnds2".
	SHA2M changes it by 2 calls to "sha256rnds2" with involving of sponge body. First call changes sponge, second -
	"working_area". Total count of calls to "sha256rnds2" is twice greater than in SHA2-256.
	But we measure it by changing xmm's in pair xmm1,xmm2 - to have parallel with SHA2-256.

	Total count of SHA2-256 permutation rounds in SHA2M is 128.
	Total count of calls to "sha256rnds2" is 64.
	Total count of calls to "sha256rnds2" that changes "working_area" is 32 - the same with SHA2-256.
	Another 32 calls to "sha256rnds2" change sponge body.

	Sequence xmm3...xmm12 is passed three times making 30 "rounds". xmm3,xmm4 are passed in addition to complete 32 "rounds".

	Before each sequence xmm3...xmm12 (and last pair xmm3,xmm4) element of asymmetry is xor-ed to first 4 bytes of state,
	e.g. to first 4 bytes of xmm1.

	xmm1: |-----|-----|-----|-----|
	      ^     ^
	      |-----|
		 lfsr_area

	Initial value of "lfsr" is 0x00000001.
	Linear feedback shift register is used to generate deterministic non-repeatable sequence with maximal period (2^32-1).
	It uses configuration Galua with reversed polinomial 0xea000001. It gives short code for making new values.
	"lfsr" is used through entire message processing (not for each chunk) - it gives better asymmetry.

	After processing all chunks (or without processing in case of length == 0), residue of sponge {xmm5...xmm12}
	is compressed by "sha256rnds2" to {xmm3,xmm4} with xmm0 == 0 in following order:

	xmm3 <- xmm5
	xmm4 <- xmm6
	xmm3 <- xmm7
	xmm4 <- xmm8
	xmm3 <- xmm9
	xmm4 <- xmm10
	xmm3 <- xmm11
	xmm4 <- xmm12

	xmm:    01 02 03 04 05 06 07 08 09 10 11 12
	state: |--|--|--|--|--|--|--|--|--|--|--|--|
	             ^     ^                       ^
	             |-----|-----------------------|
		        compress      sponge_residue

	Low 64 bytes of state (xmm1...xmm4) are returned as hash value:

	xmm:    01 02 03 04 05 06 07 08 09 10 11 12
	state: |--|--|--|--|--|--|--|--|--|--|--|--|
	       ^           ^
	       |-----------|
		    hash_value
*/

/*	Calculates SHA2M hash
	"length" - length of message in bytes
	"hash" must point to buffer 64 bytes
	"message" and "hash" must have levelling 16 bytes
*/
extern "C" proc sha2m_hash(const byte * message, const uint length, byte * hash);
