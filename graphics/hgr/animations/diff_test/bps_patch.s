; details on .bps format here:
;	https://github.com/blakesmith/rombp/blob/master/docs/bps_spec.md

MAXSIZE	= 8192



bps_patch:

	lda	#$0
	sta	OUTL
	sta	INL
	sta	TARGETL
	lda	#$20
	sta	INH
	lda	#$40
	sta	OUTH
	sta	TARGETH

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

;	jsr	wait_until_keypress

	; get target size (TODO: SKIP)

	jsr	number_decode

;	jsr	wait_until_keypress

	; get metadata size (TODO: SKIP)

	jsr	number_decode

;	jsr	wait_until_keypress
	; ASSUMING IT'S 0, otherwise add this to patch pointer

bps_patch_loop:

	jsr	number_decode		; get next number

	; get length (number>>2)+1

	lda	NUMBERH
	sta	LENGTHH
	lda	NUMBERL

					; shift 16-bits right by 2
	lsr	LENGTHH
	ror
	lsr	LENGTHH
	ror
	clc
	adc	#1
	sta	LENGTHL
	lda	#0
	adc	LENGTHH
	sta	LENGTHH

	; command is in lower 2 bits

	lda	NUMBERL
	and	#3
	beq	source_read	; if 0
	cmp	#1
	beq	target_read
	cmp	#2
	bne	target_copy
;	beq	source_copy
	jmp	source_copy
	;============================
	; target copy (3)
target_copy:

	ldy	#0

	jsr	number_decode	; GET OFFSET

	; offset=((offset&1)?-1:1)*(offset>>1);
	lsr	NUMBERH
	ror	NUMBERL

	; if carry set than make negative
	bcc	target_copy_update_offset

	sec			; Ensure carry is set
	lda	#0		; Load constant zero
	sbc	NUMBERL		; subtract the least significant byte
	sta	NUMBERL		; and store the result
	lda	#0		; Load constant zero again
	sbc	NUMBERH		; subtract the most significant byte
	sta	NUMBERH		; and store the result
target_copy_update_offset:
	; target_pointer+=offset;

	clc
	lda	NUMBERL
	adc	TARGETL
	sta	TARGETL
	lda	NUMBERH
	adc	TARGETH
	sta	TARGETH

target_copy_loop:

	; output[output_pointer++]=output[target_pointer++];

	lda	(TARGETL),Y
	jsr	inc_target

	sta	(OUTL),Y
	jsr	inc_output

	; decrement length and see if hit 0:00
	dec	LENGTHL
;	lda	LENGTHL
;	cmp	#$ff
	bne	target_copy_loop
	dec	LENGTHH
;	lda	LENGTHH
;	cmp	#$ff
	bpl	target_copy_loop


	jmp	done_action

	;=======================
	; source read (0)
source_read:

source_read_loop:

	lda	OUTH
	eor	#$60	; hack
	sta	OUTH
	lda	(OUTL),Y
	pha
	lda	OUTH
	eor	#$60	; hack
	sta	OUTH
	pla

	sta	(OUTL),Y

;			output[output_pointer]=input[output_pointer];

	jsr	inc_output		; increment output pointer

	; decrement length and see if hit 0:00
	dec	LENGTHL
;	lda	LENGTHL
;	cmp	#$ff
	bne	source_read_loop
	dec	LENGTHH
;	lda	LENGTHH
;	cmp	#$ff
	bpl	source_read_loop

	jmp	done_action

	;======================
	; target read (1)
target_read:

	ldy	#0
target_read_loop:

	lda	(PATCHL),Y	; load patch_data[patch_ptr++]
	jsr	inc_patch

	sta	(OUTL),Y
	jsr	inc_output

	; decrement length and see if hit 0:00
	dec	LENGTHL
;	lda	LENGTHL
;	cmp	#$ff
	bne	target_read_loop
	dec	LENGTHH
;	lda	LENGTHH
;	cmp	#$ff
	bpl	target_read_loop


	jmp	done_action

	;=============================
	; source copy (2)
source_copy:

	ldy	#0

	; get OFFSET
	jsr	number_decode


	; offset=((offset&1)?-1:1)*(offset>>1);
	lsr	NUMBERH
	ror	NUMBERL

	; if carry set than make negative
	bcc	source_copy_update_offset

	sec			; Ensure carry is set
	lda	#0		; Load constant zero
	sbc	NUMBERL		; subtract the least significant byte
	sta	NUMBERL		; and store the result
	lda	#0		; Load constant zero again
	sbc	NUMBERH		; subtract the most significant byte
	sta	NUMBERH		; and store the result
source_copy_update_offset:
	; input_pointer+=offset;

	clc
	lda	NUMBERL
	adc	INL
	sta	INL
	lda	NUMBERH
	adc	INH
	sta	INH

source_copy_loop:
	; output[output_pointer++]=input[input_pointer++];
	lda	(INL),Y
	jsr	inc_input
	sta	(OUTL),Y
	jsr	inc_output

	; decrement length and see if hit 0:00
	dec	LENGTHL
;	lda	LENGTHL
;	cmp	#$ff
	bne	source_copy_loop
	dec	LENGTHH
;	lda	LENGTHH
;	cmp	#$ff
	bpl	source_copy_loop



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


	; number_decode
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
	lda	#0
	sta	NUMBERL
	sta	NUMBERH

number_decode_loop:

	; low byte

	ldy	#0			;  get next byte
	lda	(PATCHL),Y
	sta	DATA
	jsr	inc_patch		; 16-bit increment patch buffer

	and	#$7f			; mask off high bit

	sta	NUMBERL

	; if high bit set than done
	lda	DATA
	bmi	ndl_done

	; is anoter byte, add 1 to high byte?

	lda	NUMBERL
	ora	#$80
	sta	NUMBERL

	lda	(PATCHL),Y
	sta	DATA
	jsr	inc_patch		; 16-bit increment patch pointer

	; assume this is the high bit
	; panic if high bit not set?

	and	#$7f
	lsr
	sta	NUMBERH

	; want to add carry bit with top bit of NUMBERL?

	lda	#$0
	ror
	clc
	adc	NUMBERL
	sta	NUMBERL
	lda	#0
	adc	NUMBERH
	sta	NUMBERH

ndl_done:
	rts


inc_patch:
	inc	PATCHL
	bne	ip_noflo
	inc	PATCHH
ip_noflo:
	rts

inc_output:
	inc	OUTL
	bne	io_noflo
	inc	OUTH
io_noflo:
	rts

inc_input:
	inc	INL
	bne	ii_noflo
	inc	INH
ii_noflo:
	rts

inc_target:
	inc	TARGETL
	bne	ti_noflo
	inc	TARGETH
ti_noflo:
	rts
