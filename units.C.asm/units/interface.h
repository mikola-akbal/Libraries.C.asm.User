#pragma once

#include "..\..\common\generic.h"

/*	Structure of interface file:

	| uint64 | uint64  | uint64  | ... |      uint64     |      UTF-16 LE, null-terminated       |
	|--------|---------|---------| ... |-----------------|---------------------------------------|
	| count  | offset0 | offset1 | ... | offset(count-1) | string0, string1, ... string(count-1) | 

	"count" - uint64 - defines number of strings in the file, Intel byte order.
	"offset[count]" - array of uint64 that define offset in bytes to each string (from begin of file), Intel byte order.
	"strings" follow the array - UTF-16 LE, null-terminated. Last wchar_t of file must be null-termination symbol.
*/

/*	Allocates memory, reads interface file and checks is it's structure correct or not.
	After this check you can make safe calls to "interface_string".
*/
bool interface_read(const wchar_t * path);

const wchar_t * interface_string(const uint64 index, const wchar_t * default_string);

proc interface_release();
