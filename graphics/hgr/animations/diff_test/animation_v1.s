; testing with my v1 diff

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

	jsr	wait_until_keypress

	jmp	loop


	;===================================
	; wait some frames

wait_some:

	lda	FRAME_RATE
	jmp	wait_50ms


.include "../patch_graphics_v1.s"


graphics_frame1:
	.incbin "graphics/a2_gpp001.hgr.zx02"

;graphics_frame2:
;	.incbin "graphics/a2_gpp002.hgr.zx02"



frame01_frame03_diff:
	.include "graphics/gpp01_gpp03_diff.inc"

patches_page1_l:
	.byte	<frame01_frame03_diff

patches_page1_h:
	.byte	>frame01_frame03_diff

