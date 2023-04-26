namespace Framework
{
	#ifndef Windows_H

		#define Windows_H

		// Исключение редко используемых компонентов из заголовков Windows
		#define WIN32_LEAN_AND_MEAN

		#include <windows.h>

	#endif




	#ifndef String_H

		#define String_H

		#include <string.h>

	#endif
}




#include "errors.h"
#include "memory.h"
#include "tables.h"
#include "Критическая_Секция.h"




static
proc
piece_lock(piece_structure * piece){
	Критическая_Секция::Занять(&piece->critical_section);
}

static
proc
piece_unlock(piece_structure * piece){
	Критическая_Секция::Освободить(&piece->critical_section);
}

static
proc
piece_initialize(piece_structure * piece){
	Критическая_Секция::Инициализировать(&piece->critical_section);
	piece->first = null;
	piece->last = null;
}

static
proc
piece_release(piece_structure * piece){
	piece_lock(piece);

	page_structure * current = piece->first;
	piece->first = null;
	piece->last = null;

	piece_unlock(piece);

	Критическая_Секция::Удалить(&piece->critical_section);

	while(current){
		page_structure * next = current->next;
		memory_free(current);
		current = next;
	}
}

table_structure *
table_create(const uint64 pieces_count, const uint64 record_length, const uint64 records_per_page){
	if(pieces_count == 0 || record_length == 0 || records_per_page == 0){
		error("table_create() - pieces_count == 0 || record_length == 0 || records_per_page == 0");
		return null;
	}

	uint64 common_length = sizeof(table_structure) + pieces_count * sizeof(piece_structure);

	byte * common = memory_allocate((uint)common_length);
	if(!common){
		error("table_create() - error in memory_allocate(). common_length = ", common_length);
		return null;
	}

	table_structure * result = (table_structure *)common;
	result->pieces = (piece_structure *)(common + sizeof(table_structure));
	result->pieces_count = pieces_count;
	result->record_length = record_length;
	result->records_per_page = records_per_page;

	for(uint64 index = 0; index < pieces_count; index++){
		piece_initialize(&result->pieces[index]);
	}

	return result;
}

proc
table_release(table_structure * table){
	for(uint64 index = 0; index < table->pieces_count; index++){
		piece_release(&table->pieces[index]);
	}

	memory_free(table);
}

bool
piece_compact(table_structure * table, const uint64 piece_index){
	if(piece_index >= table->pieces_count){
		error("piece_compact() - piece_index >= table->pieces_count");
		return false;
	}

	piece_structure * piece = &table->pieces[piece_index];

	piece_lock(piece);

	if(piece->first){
		page_structure * forward_page = piece->first;
		int64 forward_index = 0;

		page_structure * backward_page = piece->last;
		int64 backward_index = table->records_per_page - 1;

		/* forward cycle */
		while(true){
			if(forward_page == backward_page) if(forward_index >= backward_index) break;

			if(!forward_page->occupied[forward_index]){
				byte * forward_record = (byte *)forward_page +
										2 * sizeof(struct page_structure_ *) +
										table->records_per_page * sizeof(bool) +
										forward_index * table->record_length;

				/* backward cycle */
				bool nested_break = false;
				while(true){
					if(forward_page == backward_page) if(forward_index >= backward_index) { nested_break = true; break; }

					bool moved = false;

					if(backward_page->occupied[backward_index]){
						byte * backward_record = (byte *)backward_page +
												2 * sizeof(struct page_structure_ *) +
												table->records_per_page * sizeof(bool) +
												backward_index * table->record_length;

						Framework::memcpy(forward_record, backward_record, (uint)table->record_length);
						forward_page->occupied[forward_index] = true;
						backward_page->occupied[backward_index] = false;
						moved = true;
					}

					backward_index--;
					if(backward_index < 0){
						page_structure * out = backward_page;
						backward_page = backward_page->previous;
						memory_free(out);
						piece->last = backward_page;
						/*	backward_page can not become null never because of exit conditions from
							forward and backward cycles - at least one page remains in piece always.
						*/
						backward_page->next = null;
						backward_index = table->records_per_page - 1;
					}

					if(moved) break;
				}
				if(nested_break) break;
			}

			forward_index++;
			if((uint64)forward_index >= table->records_per_page){
				forward_page = forward_page->next;
				/*	forward_page can not become null never because of exit condition on begin of forward cycle -
					cycle exits when forward reaches backward (backward points always on existing page and record).
				*/
				forward_index = 0;
			}
		}
	}

	piece_unlock(piece);

	return true;
}




/* Creates, initializes and appends new page (in locked piece) */
static
bool
piece_append_page(table_structure * table, piece_structure * piece){
	uint64 page_length = 2 * sizeof(struct page_structure_ *) + table->records_per_page * (sizeof(bool) + table->record_length);

	page_structure * page = (page_structure *)memory_allocate((uint)page_length);
	if(!page){
		error("piece_append_page() - error in memory_allocate(). page_length = ", page_length);
		return false;
	}

	Framework::memset(page->occupied, 0, (uint)table->records_per_page * sizeof(bool));

	page->next = null;
	page->previous = piece->last;
	piece->last = page;
	if(page->previous) page->previous->next = page;
	if(!piece->first) piece->first = page;

	return true;
}




bool
piece_enumerate_records(table_structure * table, const uint64 piece_index, record_callback occupied_callback, record_callback empty_callback){
	if(piece_index >= table->pieces_count){
		error("piece_enumerate_records() - piece_index >= table->pieces_count");
		return false;
	}

	piece_structure * piece = &table->pieces[piece_index];

	piece_lock(piece);

	bool result = true;

	if(occupied_callback){
		bool following = true;

		page_structure * current_page = piece->first;
		bool nested_break = false;
		while(current_page){
			for(uint64 index = 0; index < table->records_per_page; index++){
				if(current_page->occupied[index]){
					byte * record = (byte *)current_page +
									2 * sizeof(struct page_structure_ *) +
									table->records_per_page * sizeof(bool) +
									index * table->record_length;

					bool * occupied = &current_page->occupied[index];

					if(!occupied_callback(record, occupied, &following)){
						error("piece_enumerate_records() - error in occupied_callback()");
						result = false;
						nested_break = true;
						break;
					}

					if(!following){
						nested_break = true;
						break;
					}
				}
			}
			if(nested_break) break;

			current_page = current_page->next;
		}
	}

	if(result){
		if(empty_callback){
			if(!piece->first){
				if(!piece_append_page(table, piece)){
					error("piece_enumerate_records() - error in piece_append_page() - 1");
					result = false;
				}
			}

			bool following = true;

			page_structure * current_page = piece->first;
			bool nested_break = false;
			while(current_page){
				for(uint64 index = 0; index < table->records_per_page; index++){
					if(!current_page->occupied[index]){
						byte * record = (byte *)current_page +
										2 * sizeof(struct page_structure_ *) +
										table->records_per_page * sizeof(bool) +
										index * table->record_length;

						bool * occupied = &current_page->occupied[index];

						if(!empty_callback(record, occupied, &following)){
							error("piece_enumerate_records() - error in empty_callback()");
							result = false;
							nested_break = true;
							break;
						}

						if(!following){
							nested_break = true;
							break;
						}
					}
				}
				if(nested_break) break;

				if(!current_page->next){
					if(!piece_append_page(table, piece)){
						error("piece_enumerate_records() - error in piece_append_page() - 2");
						result = false;
					}
				}

				current_page = current_page->next;
			}
		}
	}

	piece_unlock(piece);

	return result;
}
