; details on .bps format here:
;	https://github.com/blakesmith/rombp/blob/master/docs/bps_spec.md

; NOTE: this is currently hard-coded for $20/$40 hires page1/page2


; optimization
;	$88644 558,660	original  (gpp1->gpp3)
;	$87BA8 555,944  clean up the number_decode() code
;	$86C79 552,057  more number_decode, avoid inc_patch()
;	$7DB0B 514,824  inline target inc
;	$56CC6 355,526  inline rest of increments
;	$50B39 330,553	use X for lengthL
;	$45962 285,062	don't increment pointer inside loop, use Y (2 converted)
;	$45F02		backtrack, make negate code common
;	$3E575 255,349  don't increment pointers, use Y (3 converted)
;	$3E09A 254,106	convert rest.  Why isn't this more?  I guess uncommon

bps_patch:

	; setup OUT, IN, and TARGET pointers

	lda	#$0
	sta	OUTL
	sta	INL
	sta	TARGETL
	lda	#$20
	sta	INH
	lda	#$40
	sta	OUTH
	sta	TARGETH

	; setup PATCH pointer

	lda	#<patch_start
	sta	PATCHL
	lda	#>patch_start
	sta	PATCHH

	; skip Header (TODO: SKIP)
	; 4 bytes: DSI1
	clc
	lda	PATCHL
	adc	#4
	sta	PATCHL
	lda	PATCHH
	adc	#0
	sta	PATCHH

	; get source size (TODO: SKIP)

	jsr	number_decode

	; get target size (TODO: SKIP)

	jsr	number_decode

	; get metadata size (TODO: SKIP)

	jsr	number_decode

	; ASSUMING IT'S 0, otherwise add this to patch pointer

	;==================================
	; main bps patch loop
	;==================================

bps_patch_loop:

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

	beq	source_read	; if 0
	cmp	#1
;	beq	target_read	; if 1

	bne	copy_common
	jmp	target_read

	; note: TARGET_COPY (3) and SOURCE_COPY (2) share initial code
	; else fall through to copy_common

copy_common:

	jsr	number_decode	; GET OFFSET

	; offset=((offset&1)?-1:1)*(offset>>1);
	lsr	NUMBERH
	ror	NUMBERL

	; if carry set than make negative
	bcc	copy_common_done

	; 16-bit negate

	sec			; Ensure carry is set
	lda	#0		; Load constant zero
	sbc	NUMBERL		; subtract the least significant byte
	sta	NUMBERL		; and store the result
	lda	#0		; Load constant zero again
	sbc	NUMBERH		; subtract the most significant byte
	sta	NUMBERH		; and store the result

copy_common_done:

	lda	COMMAND
	and	#$1
	bne	target_copy
	jmp	source_copy

;	beq	source_copy	; 2
	; else fall through target_copy

	;=============================
	;=============================
	; target copy (3)
	;=============================
	;=============================
target_copy:

	; target_pointer+=offset;

	clc			;
	lda	NUMBERL		; 16 bit add
	adc	TARGETL
	sta	TARGETL
	lda	NUMBERH
	adc	TARGETH
	sta	TARGETH

	ldy	#0
target_copy_loop:

	; output[output_pointer++]=output[target_pointer++];

	lda	(TARGETL),Y

	sta	(OUTL),Y

	; increment output pointers

	iny

	; wrap if > 255

	bne	no_ywrap3
	inc	TARGETH
	inc	OUTH
no_ywrap3:

	; decrement length and see if hit 0:00
	dex					;	LENGTHL
	bne	target_copy_loop
	dec	LENGTHH
	bpl	target_copy_loop

	; done, add in Y remainder to both pointers

	tya
	clc
	adc	OUTL
	sta	OUTL
	lda	#0
	adc	OUTH
	sta	OUTH

	tya
	clc
	adc	TARGETL
	sta	TARGETL
	lda	#0
	adc	TARGETH
	sta	TARGETH

	jmp	done_action

	;=============================
	;=============================
	; source read (0)
	;=============================
	;=============================

source_read:

	; FIXME: should subtract off the (OUT-IN here)
	; since we know it's hires  PAGE1/PAGE can use the $60 trick

	lda	OUTH
	eor	#$60	; hack
	sta	TEMPH

	lda	OUTL
	sta	TEMPL

	ldy	#0
source_read_loop:

	; output[output_pointer]=input[output_pointer];

	; this is a bit tricky because we've been modifying the input/output
	;	pointers

	lda	(TEMPL),Y

	sta	(OUTL),Y

	; increment output pointers

	iny

	; wrap if > 255

	bne	no_ywrap0
	inc	TARGETH
	inc	OUTH
no_ywrap0:

	; decrement length and see if hit 0:00
	dex				; LENGTHL
	bne	source_read_loop
	dec	LENGTHH
	bpl	source_read_loop

	; done, add in Y remainder
	; NOTE: don't have to add in TEMP as it isn't persistent

	tya
	clc
	adc	OUTL
	sta	OUTL
	lda	#0
	adc	OUTH
	sta	OUTH

	jmp	done_action		; bra

	;======================
	;======================
	; target read (1)
	;======================
	;======================
target_read:

	ldy	#0
target_read_loop:

	lda	(PATCHL),Y	; load patch_data[patch_ptr++]

	sta	(OUTL),Y

	; increment output pointers

	iny

	; wrap if > 255

	bne	no_ywrap1
	inc	PATCHH
	inc	OUTH
no_ywrap1:

	; decrement length and see if hit 0:00
	dex					; LENGTHL
	bne	target_read_loop
	dec	LENGTHH
	bpl	target_read_loop

	; done, add in Y remainder to both pointers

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

	jmp	done_action			; bra

	;=============================
	;=============================
	; source copy (2)
	;=============================
	;=============================
source_copy:


source_copy_update_offset:
	; input_pointer+=offset;

	clc
	lda	NUMBERL
	adc	INL
	sta	INL
	lda	NUMBERH
	adc	INH
	sta	INH

	ldy	#0
source_copy_loop:
	; output[output_pointer++]=input[input_pointer++];
	lda	(INL),Y

	sta	(OUTL),Y

	; increment output pointers

	iny

	; wrap if > 255

	bne	no_ywrap2

	inc	INH
	inc	OUTH
no_ywrap2:

	; decrement length and see if hit 0:00
	dex				; LENGTHL
	bne	source_copy_loop
	dec	LENGTHH
	bpl	source_copy_loop

	tya
	clc
	adc	OUTL
	sta	OUTL
	lda	#0
	adc	OUTH
	sta	OUTH

	tya
	clc
	adc	INL
	sta	INL
	lda	#0
	adc	INH
	sta	INH





done_action:
	; see if at end

	lda	#<PATCH_END
	cmp	PATCHL
	bne	keep_looping

	lda	#>PATCH_END
	cmp	PATCHH
	beq	bps_patch_done

keep_looping:

	jmp	bps_patch_loop

bps_patch_done:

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
