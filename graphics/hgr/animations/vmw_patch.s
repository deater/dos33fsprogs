; my own custom format, somewhat based on BPS
; technically version2, version1 was not optimized

; optimization
;	$12D6B 77,163	original  (gpp1->gpp3)

vmw_patch:

	; setup OUT and IN pointers (same place as we patch in place)

	lda	#$0
	sta	OUTL
	sta	inl_smc+1

	lda	#$20
	sta	OUTH
	sta	inh_smc+1


	; setup PATCH pointer

;	lda	#<patch_start
;	sta	PATCHL
;	lda	#>patch_start
;	sta	PATCHH

	;==================================
	; main vmw patch loop
	;==================================

vmw_patch_loop:

	jsr	number_decode		; get next number

	;==============================
	; get length (number>>2)+1

	lda	NUMBERH
	sta	LENGTHH			; store in lengthh

	lda	NUMBERL			; load in low byte for faster rotate

	lsr	LENGTHH			; shift 16-bits right by 2
	ror
	lsr	LENGTHH
	ror

	clc				; add one to length
	adc	#1
	tax				; length in X

	lda	#0			; should we branch/inc?
	adc	LENGTHH
	sta	LENGTHH

	; command is in lower 2 bits

	lda	NUMBERL
	and	#3
	sta	COMMAND
	cmp	#3
	beq	vmw_patch_done

	;==========================

	; get offset

	jsr	number_decode	; GET OFFSET

	; note: assume it's always positive (unlike bsp)

	;=============================
	; add offset to output

	clc
	lda	OUTL
	adc	NUMBERL
	sta	OUTL
	lda	OUTH
	adc	NUMBERH
	sta	OUTH


	;==========================

	lda	COMMAND

	beq	source_inline	; PATCH_METHOD_INLINE (0)


copy_from_elsewhere:		; PATCH_METHOD_ELSEWHERE (1)



	;======================
	; get src pointer

	jsr	number_decode	; src in NUMBERL/NUMBERH

	clc
inl_smc:
	lda	#0
	adc	NUMBERL
	sta	INL
inh_smc:
	lda	#$20
	adc	NUMBERH
	sta	INH

	ldy	#0
copy_elsewhere_loop:

	; output[output_pointer++]=output[copy_src++];

	lda	(INL),Y

	sta	(OUTL),Y

	; increment output pointers

	iny

	; wrap if > 255

	bne	no_ywrap3
	inc	INH
	inc	OUTH
no_ywrap3:

	; decrement length and see if hit 0:00
	dex					;	LENGTHL
	bne	copy_elsewhere_loop
	dec	LENGTHH
	bpl	copy_elsewhere_loop

	; done, add in Y remainder to OUT
	;	we don't re-use IN so no need for that

	tya
	clc
	adc	OUTL
	sta	OUTL
	lda	#0
	adc	OUTH
	sta	OUTH

	jmp	done_action

	;=============================
	;=============================
	; source inline (0)
	;=============================
	;=============================

source_inline:


	ldy	#0
source_inline_loop:

	; output[output_pointer]=patch_data[patch_pointer];


	lda	(PATCHL),Y

	sta	(OUTL),Y

	; increment output pointers

	iny

	; wrap if > 255

	bne	no_ywrap0
	inc	PATCHH
	inc	OUTH
no_ywrap0:

	; decrement length and see if hit 0:00
	dex				; LENGTHL
	bne	source_inline_loop
	dec	LENGTHH
	bpl	source_inline_loop

	; done, add in Y remainder

	tya
	clc
	adc	OUTL
	sta	OUTL
	lda	#0
	adc	OUTH
	sta	OUTH

	tya
	clc
	adc	PATCHL
	sta	PATCHL
	lda	#0
	adc	PATCHH
	sta	PATCHH


;	jmp	done_action		; bra

done_action:
	; see if at end

;	lda	#<PATCH_END
;	cmp	PATCHL
;	bne	keep_looping

;	lda	#>PATCH_END
;	cmp	PATCHH
;	beq	vmw_patch_done

keep_looping:

	jmp	vmw_patch_loop

vmw_patch_done:

	rts





	;======================================================
	; number_decode
	;======================================================
	;	assume not greater than 16 bits
	;	which should be safe as we assume 8k buffers

	; read byte
	;	take bottom 7 bits and shift it into number
	;	if high bit set then done

	;	abcd efgh
	;	if high bit set, number is (0bcd efgh)+1
	;	if not read again
	;	ijkl mnop
	;	number jk lmno pbcd efgh

number_decode:
	ldy	#0			;  used for addressign
;	sty	NUMBERL			; NUMBERL always written?
	sty	NUMBERH

number_decode_loop:

	; handle low byte, if high bit not set than just value&0x7f

	lda	(PATCHL),Y		; load byte
	php				; save flags bit (N)
	iny				; point to next byte

	and	#$7f			; mask off high bit
	sta	NUMBERL

	; if high bit was set than done
	plp
	bmi	ndl_done

	; value continues into second byte
second_byte:

	asl	NUMBERL			; for later

	lda	(PATCHL),Y		; load byte
	iny				; point to next byte

	; ASSUME smaller than 14-bit so don't check if more bits happen
	; panic if high bit not set?

	and	#$7f
	lsr				; shift right (into C)
	sta	NUMBERH			; set up high byte

	; rotate the bit to top of NUMBERL

	ror	NUMBERL

	; add one in (this is part of encoding )

	clc
	lda	#$80
	adc	NUMBERL
	sta	NUMBERL
	lda	#0			; 2
	adc	NUMBERH			; 2
	sta	NUMBERH			; 3
nl_noflo:


ndl_done:
	; increment patch pointer
	; 16-bit add

	tya				; y is 1 or 2

	clc
	adc	PATCHL
	sta	PATCHL
	lda	#0
	adc	PATCHH
	sta	PATCHH

	ldy	#0

	rts
