; typedef struct {
;     uint64 Length;
;     uint64 buffer_length;
;     uint64 * buffer;
; } unsigned_big_number;

unsigned_big_number struct
	; underlined - because masm gives error on "Length" sometimes
	Length_ dq ?
	buffer_length dq ?
	buffer dq ?
unsigned_big_number ends

; Define this if you need performance profiling of routines for this module
;BIG_NUMBERS_PERFORMANCE_PROFILING = 1

IFDEF BIG_NUMBERS_PERFORMANCE_PROFILING
	EXTERN time_stamp_counter: PROC

	EXTERN big_numbers_performance_bit_length: QWORD
	EXTERN big_numbers_performance_lowest_zero_bits_length: QWORD
	EXTERN big_numbers_performance_increment: QWORD
	EXTERN big_numbers_performance_decrement: QWORD
	EXTERN big_numbers_performance_zero_unsigned: QWORD
	EXTERN big_numbers_performance_multiplicate_simple: QWORD
	EXTERN big_numbers_performance_square: QWORD
	EXTERN big_numbers_performance_add_to_offset: QWORD
	EXTERN big_numbers_performance_subtract: QWORD
	EXTERN big_numbers_performance_shift_right: QWORD
	EXTERN big_numbers_performance_shift_left: QWORD
	EXTERN big_numbers_performance_compare: QWORD
	EXTERN big_numbers_performance_squeeze_length: QWORD
ENDIF
