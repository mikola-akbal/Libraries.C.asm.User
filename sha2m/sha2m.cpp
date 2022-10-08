#include <string.h>

#include "..\..\common\generic.h"
#include "sha2m.h"

/* Microsoft Visual Studio x86-64 */
#if defined(_M_AMD64)
	/* Realization in assembler module */
#else

/* Rotate right uint32 */
#define ror(value, bits) (((value) >> (bits)) | ((value) << (32 - (bits))))

/*	Chunk to schedule expansion, identical to SHA2-256
	SHA2M expands "xor_area" instead of chunk
*/
proc
sha256schedule_c(const byte * xor_area, byte * schedule){
	/* Copy xor_area to begin of schedule */
	for(uint32 i = 0; i < 8; i++) *((uint64 *)schedule + i) = *((uint64 *)xor_area + i);

	for(uint32 index = 16; index < 64; index++){
		uint32 wi15 = ((uint32 *)schedule)[index - 15];
		uint32 s0 = ror(wi15, 7) ^ ror(wi15, 18) ^ (wi15 >> 3);
		uint32 wi2 = ((uint32 *)schedule)[index - 2];
		uint32 s1 = ror(wi2, 17) ^ ror(wi2, 19) ^ (wi2 >> 10);
		((uint32 *)schedule)[index] = ((uint32 *)schedule)[index - 16] + s0 + ((uint32 *)schedule)[index - 7] + s1;
	}
}

/* Equivalent of instruction "sha256rnds2" */
proc
sha256rnds2_c(byte * xmm1, const byte * xmm2, const byte * xmm0){
	uint32 h = ((uint32 *)xmm1)[0];
	uint32 g = ((uint32 *)xmm1)[1];
	uint32 d = ((uint32 *)xmm1)[2];
	uint32 c = ((uint32 *)xmm1)[3];

	uint32 f = ((uint32 *)xmm2)[0];
	uint32 e = ((uint32 *)xmm2)[1];
	uint32 b = ((uint32 *)xmm2)[2];
	uint32 a = ((uint32 *)xmm2)[3];

	for(uint32 i = 0; i <= 1; i++){
		uint32 s1 = ror(e, 6) ^ ror(e, 11) ^ ror(e, 25);
		uint32 ch = (e & f) ^ ((~e) & g);
		uint32 temp1 = h + s1 + ch + ((uint32 *)xmm0)[i];
		uint32 s0 = ror(a, 2) ^ ror(a, 13) ^ ror(a, 22);
		uint32 maj = (a & b) ^ (a & c) ^ (b & c);
		uint32 temp2 = s0 + maj;

		h = g;
		g = f;
		f = e;
		e = d + temp1;
		d = c;
		c = b;
		b = a;
		a = temp1 + temp2;
	}

	((uint32 *)xmm1)[0] = f;
	((uint32 *)xmm1)[1] = e;
	((uint32 *)xmm1)[2] = b;
	((uint32 *)xmm1)[3] = a;
}

extern "C"
proc
sha2m_hash(const byte * message, const uint length, byte * hash){
	byte state[12 * 16];
	memset(state, 0, sizeof(state));

	byte * xmm1  = state +  0 * 16;
	byte * xmm2  = state +  1 * 16;
	byte * xmm3  = state +  2 * 16;
	byte * xmm4  = state +  3 * 16;
	byte * xmm5  = state +  4 * 16;
	byte * xmm6  = state +  5 * 16;
	byte * xmm7  = state +  6 * 16;
	byte * xmm8  = state +  7 * 16;
	byte * xmm9  = state +  8 * 16;
	byte * xmm10 = state +  9 * 16;
	byte * xmm11 = state + 10 * 16;
	byte * xmm12 = state + 11 * 16;

	*(uint64 *)xmm12 = (uint64)(length * 8);

	uint32 lfsr = 0x00000001;

	uint chunk_count = length / 64;
	if(length % 64) chunk_count++;

	for(uint chunk_index = 0; chunk_index < chunk_count; chunk_index++){
		const byte * chunk = message + chunk_index * 64;

		uint chunk_length;
		if(chunk_index == chunk_count - 1) chunk_length = length - chunk_index * 64;
		else chunk_length = 64;

		/* XOR chunk to state */
		uint eights = chunk_length / sizeof(uint64);
		for(uint index = 0; index < eights; index++) *((uint64 *)state + index) ^= *((uint64 *)chunk + index);
		uint residue = chunk_length - eights * sizeof(uint64);
		for(uint index = 0; index < residue; index++) *(state + eights * sizeof(uint64) + index) ^= *(chunk + eights * sizeof(uint64) + index);

		byte schedule[256];
		sha256schedule_c(state, schedule);

		/*	round_keys - index of first round key: 0,2,4...62
			destination_1_xmm  }
			source_1_xmm       }  xmm's of permutations
			destination_2_xmm  }
			source_2_xmm       }
		*/
		#define round(round_keys, destination_1_xmm, source_1_xmm, destination_2_xmm, source_2_xmm)	\
				{																					\
					sha256rnds2_c(destination_1_xmm, source_1_xmm, schedule + round_keys * 4);		\
					sha256rnds2_c(destination_2_xmm, source_2_xmm, schedule + round_keys * 4);		\
				}																					\

		#define following_lfsr()											\
				{															\
					if(lfsr & 0x00000001){									\
						lfsr = ((lfsr ^ 0xea000001) >> 1) | 0x80000000;		\
					}														\
					else {													\
						lfsr >>= 1;											\
					}														\
				}															\

		*(uint32 *)xmm1 ^= lfsr;
		following_lfsr();

		round( 0, xmm3,  xmm1, xmm2, xmm3);
		round( 2, xmm4,  xmm2, xmm1, xmm4);
		round( 4, xmm5,  xmm1, xmm2, xmm5);
		round( 6, xmm6,  xmm2, xmm1, xmm6);
		round( 8, xmm7,  xmm1, xmm2, xmm7);
		round(10, xmm8,  xmm2, xmm1, xmm8);
		round(12, xmm9,  xmm1, xmm2, xmm9);
		round(14, xmm10, xmm2, xmm1, xmm10);
		round(16, xmm11, xmm1, xmm2, xmm11);
		round(18, xmm12, xmm2, xmm1, xmm12);

		*(uint32 *)xmm1 ^= lfsr;
		following_lfsr();

		round(20, xmm3,  xmm1, xmm2, xmm3);
		round(22, xmm4,  xmm2, xmm1, xmm4);
		round(24, xmm5,  xmm1, xmm2, xmm5);
		round(26, xmm6,  xmm2, xmm1, xmm6);
		round(28, xmm7,  xmm1, xmm2, xmm7);
		round(30, xmm8,  xmm2, xmm1, xmm8);
		round(32, xmm9,  xmm1, xmm2, xmm9);
		round(34, xmm10, xmm2, xmm1, xmm10);
		round(36, xmm11, xmm1, xmm2, xmm11);
		round(38, xmm12, xmm2, xmm1, xmm12);

		*(uint32 *)xmm1 ^= lfsr;
		following_lfsr();

		round(40, xmm3,  xmm1, xmm2, xmm3);
		round(42, xmm4,  xmm2, xmm1, xmm4);
		round(44, xmm5,  xmm1, xmm2, xmm5);
		round(46, xmm6,  xmm2, xmm1, xmm6);
		round(48, xmm7,  xmm1, xmm2, xmm7);
		round(50, xmm8,  xmm2, xmm1, xmm8);
		round(52, xmm9,  xmm1, xmm2, xmm9);
		round(54, xmm10, xmm2, xmm1, xmm10);
		round(56, xmm11, xmm1, xmm2, xmm11);
		round(58, xmm12, xmm2, xmm1, xmm12);

		*(uint32 *)xmm1 ^= lfsr;
		following_lfsr();

		round(60, xmm3,  xmm1, xmm2, xmm3);
		round(62, xmm4,  xmm2, xmm1, xmm4);
	}

	byte xmm_zero[16];
	((uint64 *)xmm_zero)[0] = 0;
	((uint64 *)xmm_zero)[1] = 0;

	sha256rnds2_c(xmm3, xmm5,  xmm_zero);
	sha256rnds2_c(xmm4, xmm6,  xmm_zero);
	sha256rnds2_c(xmm3, xmm7,  xmm_zero);
	sha256rnds2_c(xmm4, xmm8,  xmm_zero);
	sha256rnds2_c(xmm3, xmm9,  xmm_zero);
	sha256rnds2_c(xmm4, xmm10, xmm_zero);
	sha256rnds2_c(xmm3, xmm11, xmm_zero);
	sha256rnds2_c(xmm4, xmm12, xmm_zero);

	memcpy(hash, state, sha2m_length);
}

#endif
