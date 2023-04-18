#pragma once




#include ".\Generic.h"
#include ".\critical.sections.h"




/*	Tables in memory.

*/

/* Structure-placeholder for record */
typedef struct {
	/* Some fields */
	uint64 some_field_0;
	uint64 some_field_1;
} record_place_holder;

/*	Pages are created with size according to parameters "record_length" and "records_per_page".

*/
typedef struct page_structure_ {
	struct page_structure_ * previous;
	struct page_structure_ * next;
	/* Marker for corresponding record - occupied or not. Array of bool[records_per_page] */
	bool occupied[1];
	/* Array of records - record_length[records_per_page] */
	record_place_holder record[1];
} page_structure;

typedef struct {
	/* critical_section guarding piece */
	critical_section_body critical_section;
	/* Access to first and last page */
	page_structure * first;
	page_structure * last;
} piece_structure;

typedef struct {
	/* Array of pieces */
	piece_structure * pieces;
	/* Count of pieces */
	uint64 pieces_count;
	/* Record length in bytes */
	uint64 record_length;
	/* Records per page */
	uint64 records_per_page;
} table_structure;

table_structure * table_create(const uint64 pieces_count, const uint64 record_length, const uint64 records_per_page);
proc table_release(table_structure * table);

bool piece_compact(table_structure * table, const uint64 piece_index);

/*	Callback function for record while enumeration.
	"record" and "occupied" are pointers to corresponding fields.
	Flag "following" is set by the caller to "true", set it to "false"
	if you want to exit the enumeration cycle.
	Return value of "true" signalizes about absence of errors.
*/
typedef bool (*record_callback)(byte * record, bool * occupied, bool * following);

/*	Locks specified piece of table and does with it the following atomically in sequence:

	1) calls "occupied_callback" for each occupied record (or until flag "following" is set to false);
	2) calls "empty_callback" for empty records until flag "following" is set to false.

	Both callbacks can be null.
*/
bool piece_enumerate_records(table_structure * table, const uint64 piece_index, record_callback occupied_callback, record_callback empty_callback);
