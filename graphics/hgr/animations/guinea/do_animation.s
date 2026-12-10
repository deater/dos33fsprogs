;.include "zp.inc"
;.include "../hardware.inc"
;.include "qload.inc"
;.include "music.inc"
;.include "common_defines.inc"

.include "patches.inc"

	;=======================================
	; guinea pig animation by Jeff Mumm
	;=======================================

do_guinea:

	bit	KEYRESET	; just to be safe

	;=================================
	; init vars
	;=================================

	lda	#0
	sta	FRAME_RATE

	;=================================
	; init graphics
	;=================================

;	bit	SET_GR
;	bit	HIRES
;	bit	FULLGR
;
;	bit	PAGE1		; display page1

	;==============================================
	; already loaded starter graphics in BACKGROUND


	;=======================
	; start music

	lda	SOUND_STATUS
	and	#SOUND_MOCKINGBOARD
	beq	no_music

yes_music:
	cli
no_music:

	lda	#0
	sta	DRAW_PAGE
	sta	WHICH

animation_loop:

	; draw page1, view page2

	ldx	WHICH

        ; setup PATCH pointer

	lda	patch_data_l,X
	sta	PATCHL
	lda	patch_data_h,X
	sta	PATCHH

	jsr	vmw_patch

	jsr	draw_sound_bars

	jsr	wait_some

;	jsr	wait_until_keypress

	jsr	hgr_page_flip

	inc	WHICH
	lda	WHICH
	cmp	#24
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

	jsr	make_green
	jmp	keep_going

check_o:
	cmp	#'O'+$80
	bne	check_plus

	jsr	make_orange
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


	;===================================
	; wait some frames

wait_some:

	lda	SOUND_STATUS
	and	#SOUND_MOCKINGBOARD
	bne	wait_mockingboard

wait_nomock:
	lda	FRAME_RATE
	jmp	wait_50ms

wait_mockingboard:
	lda	FRAME_RATE
	jmp	wait_ticks

.include "../vmw_patch.s"
.include "../change_palette.s"
.include "../sound_bars.s"


patch_data_l:
	.byte	<gpp0102_gpp0302
	.byte	<gpp0302_gpp0304
	.byte	<gpp0304_gpp0504
	.byte	<gpp0504_gpp0506
	.byte	<gpp0506_gpp0706
	.byte	<gpp0706_gpp0708
	.byte	<gpp0708_gpp0908
	.byte	<gpp0908_gpp0910
	.byte	<gpp0910_gpp1110
	.byte	<gpp1110_gpp1112
	.byte	<gpp1112_gpp1312
	.byte	<gpp1312_gpp1314
	.byte	<gpp1314_gpp1514
	.byte	<gpp1514_gpp1516
	.byte	<gpp1516_gpp1716
	.byte	<gpp1716_gpp1718
	.byte	<gpp1718_gpp1918
	.byte	<gpp1918_gpp1920
	.byte	<gpp1920_gpp2120
	.byte	<gpp2120_gpp2122
	.byte	<gpp2122_gpp2322
	.byte	<gpp2322_gpp2324
	.byte	<gpp2324_gpp0124
	.byte	<gpp0124_gpp0102

patch_data_h:
	.byte	>gpp0102_gpp0302
	.byte	>gpp0302_gpp0304
	.byte	>gpp0304_gpp0504
	.byte	>gpp0504_gpp0506
	.byte	>gpp0506_gpp0706
	.byte	>gpp0706_gpp0708
	.byte	>gpp0708_gpp0908
	.byte	>gpp0908_gpp0910
	.byte	>gpp0910_gpp1110
	.byte	>gpp1110_gpp1112
	.byte	>gpp1112_gpp1312
	.byte	>gpp1312_gpp1314
	.byte	>gpp1314_gpp1514
	.byte	>gpp1514_gpp1516
	.byte	>gpp1516_gpp1716
	.byte	>gpp1716_gpp1718
	.byte	>gpp1718_gpp1918
	.byte	>gpp1918_gpp1920
	.byte	>gpp1920_gpp2120
	.byte	>gpp2120_gpp2122
	.byte	>gpp2122_gpp2322
	.byte	>gpp2322_gpp2324
	.byte	>gpp2324_gpp0124
	.byte	>gpp0124_gpp0102


