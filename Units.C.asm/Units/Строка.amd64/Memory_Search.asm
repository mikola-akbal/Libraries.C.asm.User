_DATA SEGMENT
_DATA ENDS

_TEXT SEGMENT

;---------------------------------------------------------------------------------------------------
; extern "C"
; byte *
; Memory_Search
; (
;     readonly byte * readonly Область_Поиска,
;     readonly uint Длина_Области_Поиска,
;     readonly byte * readonly Искомое,
;     readonly uint Длина_Искомого
; )
;---------------------------------------------------------------------------------------------------
	PUBLIC Memory_Search
	Memory_Search PROC

				; assign aliases of arguments
				Oblast_Poiska TEXTEQU <rcx>
				Dlina_Oblasti_Poiska TEXTEQU <rdx>
				Iskomoe TEXTEQU <r8>
				Dlina_Iskomogo TEXTEQU <r9>

		; Сохранить неизменяемые регистры
		push rsi
		push rdi

		; if (Dlina_Oblasti_Poiska < Dlina_Iskomogo) return null;
		cmp Dlina_Oblasti_Poiska, Dlina_Iskomogo
		jb Null

				; rdx - переназначить для "Posledniy_Ukazatel"
				Dlina_Oblasti_Poiska TEXTEQU <undef>
				Posledniy_Ukazatel TEXTEQU <rdx>

		; readonly byte * readonly Posledniy_Ukazatel = Oblast_Poiska + Dlina_Oblasti_Poiska - Dlina_Iskomogo;
		sub Posledniy_Ukazatel, Dlina_Iskomogo
		add Posledniy_Ukazatel, Oblast_Poiska

				; r10 - назначить для "Kolicestvo_Segmentov"
				Kolicestvo_Segmentov TEXTEQU <r10>

				; r11 - назначить для "residue"
				residue TEXTEQU <r11>

		; readonly uint Kolicestvo_Segmentov = Dlina_Iskomogo / length(uint);
		mov Kolicestvo_Segmentov, Dlina_Iskomogo
		shr Kolicestvo_Segmentov, 3

		; readonly uint residue = Dlina_Iskomogo % length(uint);
		mov residue, Dlina_Iskomogo
		and residue, 7

		; Dlina_Iskomogo = Oblast_Poiska (before reassign)
		mov Dlina_Iskomogo, Oblast_Poiska

				; r9 - переназначить для "Oblast_Poiska"
				Dlina_Iskomogo TEXTEQU <undef>
				Oblast_Poiska TEXTEQU <undef>
				Oblast_Poiska TEXTEQU <r9>

	;************************* Цикл поиска *****************************

			; for(; Oblast_Poiska <= Posledniy_Ukazatel; Oblast_Poiska++){

	Search_Cycle:

					; rsi - назначить для "Source"
					Source TEXTEQU <rsi>

					; rdi - назначить для "Destination"
					Destination TEXTEQU <rdi>

			; Source = Iskomoe
			mov Source, Iskomoe

			; Destination = Oblast_Poiska
			mov Destination, Oblast_Poiska

					; rcx - назначить для "Counter" в REP
					Counter TEXTEQU <rcx>

			; Counter = Kolicestvo_Segmentov
			mov Counter, Kolicestvo_Segmentov

			; set Zero Flag to 0 - for case (Kolicestvo_Segmentov == 0) - cmpsq is not executed in this case
			xor rax, rax

			; repeat "cmpsq" Kolicestvo_Segmentov times or until non-equal segment found
			repe cmpsq

			; if (non-equal segment found) goto Continue;
			jne Continue

			; Counter = residue
			mov Counter, residue

			; repeat "cmpsb" residue times or until non-equal byte found
			repe cmpsb

			; if (non-equal byte found) goto Continue;
			jne Continue

			; Результат = Oblast_Poiska
			mov rax, Oblast_Poiska
			jmp Exit

	Continue:

			; Oblast_Poiska++
			inc Oblast_Poiska

			; if (Oblast_Poiska <= Posledniy_Ukazatel) goto Search_Cycle
			cmp Oblast_Poiska, Posledniy_Ukazatel
			jbe Search_Cycle

	;********************** Цикл поиска - конец **************************

	Null:

		; Результат = null
		xor rax, rax

	Exit:

		; Восстановить неизменяемые регистры
		pop rdi
		pop rsi

		ret

	Memory_Search ENDP
;---------------------------------------------------------------------------------------------------

_TEXT ENDS

END






