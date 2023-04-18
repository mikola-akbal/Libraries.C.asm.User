namespace Framework
{
	#ifndef Stdlib_H

		#define Stdlib_H

		/* rand_s depends on the RtlGenRandom API, which is only available in Windows XP and later. */
		#define _CRT_RAND_S

		#include <stdlib.h>

	#endif
}




#include ".\Generic.h"

#include ".\memory.h"
#include ".\errors.h"
#include ".\time.h"




static
proc
Seed_Rand()
{
	unsigned int Seed_Value;




	nano_seconds Nano_Seconds;

	if (nanoseconds_since_unix_epoch(&Nano_Seconds) == true)
	{
		Seed_Value = Nano_Seconds.nanoseconds;
	}
	else
	{
		Seed_Value = 0xAE248522;
	}




	Framework::srand(Seed_Value);
}




static
uint64
Rand_S()
{
	uint64 Result;

	uint32 Half;




	if (Framework::rand_s(&Half))
	{
		error_errno();

		error("Rand_S() - error in Framework::rand_s()");

		*((uint16 *)&Half + 0) = (uint16)Framework::rand();

		*((uint16 *)&Half + 1) = (uint16)Framework::rand();
	}

	Result = (uint64)Half << 32;




	if (Framework::rand_s(&Half))
	{
		error_errno();

		error("Rand_S() - error in Framework::rand_s()");

		*((uint16 *)&Half + 0) = (uint16)Framework::rand();

		*((uint16 *)&Half + 1) = (uint16)Framework::rand();
	}

	Result |= (uint64)Half;




	return Result;
}




byte *
Allocate_Buffer_Of_Certain_Length_And_Fill_It_With_Random_Values(const uint Buffer_Length)
{
	if (Buffer_Length == 0)
	{
		error(L"Allocate_Buffer_Of_Certain_Length_And_Fill_It_With_Random_Values() - Length == 0");

		return null;
	}




	byte * Buffer = memory_allocate(Buffer_Length);

	if (Buffer == null)
	{
		error_uint64(L"Allocate_Buffer_Of_Certain_Length_And_Fill_It_With_Random_Values() - error in memory_allocate(). Buffer_Length = ", Buffer_Length);

		return null;
	}




	Seed_Rand();




	byte * Current_Pointer = Buffer;




	while (true)
	{
		if (Current_Pointer >= Buffer + Buffer_Length)
		{
			break;
		}




		uint64 Random_Value = Rand_S();




		uint Residue = Buffer + Buffer_Length - Current_Pointer;

		// Whole uint64
		if (sizeof(uint64) <= Residue)
		{
			*(uint64 *)Current_Pointer = Random_Value;

			Current_Pointer += sizeof(uint64);
		}
		// Less then uint64
		else
		{
			for (uint Index = 0; Index < Residue; Index++)
			{
				byte Random_Byte = (byte)Random_Value;

				*Current_Pointer = Random_Byte;

				Current_Pointer++;

				Random_Value >>= 8;
			}
		}
	}




	return Buffer;
}




byte *
Allocate_Buffer_Of_Random_Length_And_Fill_It_With_Random_Values(const uint Minimal_Length, const uint Maximal_Length)
{
	if (Minimal_Length == 0)
	{
		error(L"Allocate_Buffer_Of_Random_Length_And_Fill_It_With_Random_Values() - Minimal_Length == 0");

		return null;
	}

	if (Minimal_Length > Maximal_Length)
	{
		error(L"Allocate_Buffer_Of_Random_Length_And_Fill_It_With_Random_Values() - Minimal_Length > Maximal_Length");

		return null;
	}




	uint Difference = Maximal_Length - Minimal_Length + 1; // Difference > 0

	Seed_Rand();

	uint64 Random_Value = Rand_S();

	uint Random_Offset = Random_Value % Difference;

	uint Random_Length = Minimal_Length + Random_Offset;




	return Allocate_Buffer_Of_Certain_Length_And_Fill_It_With_Random_Values(Random_Length);
}
