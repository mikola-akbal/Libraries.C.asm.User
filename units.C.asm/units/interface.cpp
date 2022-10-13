#include "..\..\common\generic.h"
#include "..\files\files.h"
#include "..\memory\memory.h"
#include "..\errors\errors.h"
#include "interface.h"

static byte * interface = null;

bool
interface_read(const wchar_t * path){
	bool result = false;

	file_handle file = null;

	do {
		interface_release();

		file = file_open(path, access_read, share_read);
		if(!file){
			error(L"interface_read() - error in file_open()");
			break;
		}

		uint64 length64;
		if(!file_get_length(file, &length64)) { error("interface_read() - error in file_get_length()"); break; }
		uint32 length = (uint32)length64;

		if(length < sizeof(uint64)){
			error("interface_read() - interface file length is less then sizeof(uint64)");
			break;
		}

		interface = memory_allocate(length);
		if(!interface) { error_uint64("interface_read() - error in memory_allocate(length). length = ", length); break; }

		uint32 bytes_read;
		if(!file_read(file, interface, length, &bytes_read)) { error("interface_read() - error in file_read()"); break; }

		if(bytes_read != length){
			error("interface_read() - bytes_read != length");
			break;
		}

		/* Check is it correct */

		uint64 count = *(uint64 *)interface;

		if(count){
			if(length < sizeof(uint64) + count * sizeof(uint64)){
				error("interface_read() - file length is not enough to contain array of offsets for specified count");
				break;
			}

			uint64 * offset = (uint64 *)(interface + sizeof(uint64));
			uint64 offset_to_strings = sizeof(uint64) + count * sizeof(uint64);

			bool nested_break = false;
			for(uint64 index = 0; index < count; index++){
				if(offset[index] < offset_to_strings){
					error("interface_read() - one of indexes points before strings area");
					nested_break = true;
					break;
				}
				if(offset[index] > length - 2){
					error("interface_read() - one of indexes points out of file");
					nested_break = true;
					break;
				}
			}
			if(nested_break) break;

			if(*(wchar_t *)(interface + length - sizeof(wchar_t))){
				error("interface_read() - last symbol of strings area is not null");
				break;
			}
		}

		result = true;
	} while(null);

	file_close(file);

	if(!result){
		memory_free(interface);
		interface = null;
	}

	return result;
}

const wchar_t *
interface_string(const uint64 index, const wchar_t * default_string){
	if(!interface) return default_string;

	uint64 count = *(uint64 *)interface;

	if(index >= count) return default_string;

	uint64 * offset = (uint64 *)(interface + sizeof(uint64));

	return (const wchar_t *)(interface + offset[index]);
}

proc
interface_release(){
	memory_free(interface);
	interface = null;
}
