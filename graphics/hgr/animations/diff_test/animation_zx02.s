; testing with just zx02 each frame

.include "zp.inc"
.include "../hardware.inc"
.include "qload.inc"
.include "common_defines.inc"

	;=======================================
	; guinea pig animation by Jeff Mumm
	;=======================================

guinea:

	bit	KEYRESET	; just to be safe

	;=================================
	; init vars
	;=================================

	lda	#3
	sta	FRAME_RATE

	;=================================
	; init graphics
	;=================================

	bit	SET_GR
        bit	HIRES
        bit	FULLGR

        bit	PAGE1		; display page1

loop:
	;===========================
	; decompress frame1 to page1

	lda	#$0
	sta	DRAW_PAGE

	lda	#<graphics_frame1
	sta	zx_src_l+1
	lda	#>graphics_frame1
	sta	zx_src_h+1

	lda	#$20

	jsr	zx02_full_decomp

	jsr	wait_until_keypress

	;===========================
	; decompress frame3 to page3

	lda	#$0
	sta	DRAW_PAGE

	lda	#<graphics_frame3
	sta	zx_src_l+1
	lda	#>graphics_frame3
	sta	zx_src_h+1

	lda	#$20

	jsr	zx02_full_decomp

	jsr	wait_until_keypress

	jmp	loop

	;===========================
	; decompress frame2 to page2

	lda	#<graphics_frame2
	sta	zx_src_l+1
	lda	#>graphics_frame2
	sta	zx_src_h+1

	lda	#$40

	jsr	zx02_full_decomp


.if 0
	lda	#0
	sta	DRAW_PAGE
	sta	WHICH

animation_loop:

	; draw page1, view page2

	ldx	WHICH
	ldy	patches_page1_h,X
	lda	patches_page1_l,X
	tax

	jsr	patch_graphics

;	jsr	draw_sound_bars

	jsr	wait_some

;	jsr	wait_until_keypress

	jsr	hgr_page_flip


	; draw page2, view page1

	jsr	wait_some

;	jsr	wait_until_keypress

	ldx	WHICH
	ldy	patches_page2_h,X
	lda	patches_page2_l,X
	tax

	jsr	patch_graphics

;	jsr	draw_sound_bars

	jsr	hgr_page_flip

	inc	WHICH
	lda	WHICH
	cmp	#12
	bne	no_wrap
	lda	#0
	sta	WHICH
no_wrap:
	;=====================
	; handle keyboard

	lda	KEYPRESS
	bpl	keep_going

	bit	KEYRESET

check_g:
	cmp	#'G'+$80
	bne	check_o

;	jsr	make_green
	jmp	keep_going

check_o:
	cmp	#'O'+$80
	bne	check_plus

;	jsr	make_orange
	jmp	keep_going

check_plus:
	cmp	#'+'+$80
	bne	check_minus

	inc	FRAME_RATE

	jmp	keep_going

check_minus:
	cmp	#'-'+$80
	bne	keep_going

	dec	FRAME_RATE		; minimum 0
	bpl	keep_going
	lda	#0
	sta	FRAME_RATE

	beq	keep_going		; bra


keep_going:
	jmp	animation_loop

.endif
	;===================================
	; wait some frames

wait_some:

;	lda	SOUND_STATUS
;	and	#SOUND_MOCKINGBOARD
;	bne	wait_mockingboard

wait_nomock:
	lda	FRAME_RATE
	jmp	wait_50ms

;wait_mockingboard:
;	lda	FRAME_RATE
;	jmp	wait_ticks


graphics_frame1:
	.incbin "graphics/a2_gpp001.hgr.zx02"

graphics_frame2:
	.incbin "graphics/a2_gpp002.hgr.zx02"

graphics_frame3:
	.incbin "graphics/a2_gpp003.hgr.zx02"



