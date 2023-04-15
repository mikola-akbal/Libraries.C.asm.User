_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;	"row0" - unchanged. "row1", "row2", "row3" - rotate left for 1, 2, 3 bytes:
;
;	|  0  4  8 12 |      |  0  4  8 12 |
;	|  1  5  9 13 |  =>  |  5  9 13  1 |
;	|  2  6 10 14 |      | 10 14  2  6 |
;	|  3  7 11 15 |      | 15  3  7 11 |

;--------------------------------------------------------------------------------------------------------------------------------------------------------------
; proc aes_shift_rows(byte * state);
;--------------------------------------------------------------------------------------------------------------------------------------------------------------
	PUBLIC aes_shift_rows
	aes_shift_rows PROC

		; uint8 value1 = state[1];
		mov ah, byte ptr [rcx + 1]
		; state[1] = state[5];
		mov al, byte ptr [rcx + 5]
		mov byte ptr [rcx + 1], al
		; state[5] = state[9];
		mov al, byte ptr [rcx + 9]
		mov byte ptr [rcx + 5], al
		; state[9] = state[13];
		mov al, byte ptr [rcx + 13]
		mov byte ptr [rcx + 9], al
		; state[13] = value1;
		mov byte ptr [rcx + 13], ah

		; uint8 value2 = state[2];
		mov ah, byte ptr [rcx + 2]
		; state[2] = state[10];
		mov al, byte ptr [rcx + 10]
		mov byte ptr [rcx + 2], al
		; state[10] = value2;
		mov byte ptr [rcx + 10], ah

		; uint8 value6 = state[6];
		mov ah, byte ptr [rcx + 6]
		; state[6] = state[14];
		mov al, byte ptr [rcx + 14]
		mov byte ptr [rcx + 6], al
		; state[14] = value6;
		mov byte ptr [rcx + 14], ah

		; uint8 value3 = state[3];
		mov ah, byte ptr [rcx + 3]
		; state[3] = state[15];
		mov al, byte ptr [rcx + 15]
		mov byte ptr [rcx + 3], al
		; state[15] = state[11];
		mov al, byte ptr [rcx + 11]
		mov byte ptr [rcx + 15], al
		; state[11] = state[7];
		mov al, byte ptr [rcx + 7]
		mov byte ptr [rcx + 11], al
		; state[7] = value3;
		mov byte ptr [rcx + 7], ah

		ret

	aes_shift_rows ENDP
;--------------------------------------------------------------------------------------------------------------------------------------------------------------

_TEXT ENDS

END






