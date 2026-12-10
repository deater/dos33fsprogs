; Loader

.include "zp.inc"
.include "../hardware.inc"
.include "music.inc"

.include "common_defines.inc"
.include "qboot.inc"

qload_start:

	; init the write code
;	lda	WHICH_SLOT
;	jsr	popwr_init

	; first time entry
	; start by loading text title

;	lda	#0			; load ZW engine
;	sta	WHICH_LOAD

	lda	#1
	sta	CURRENT_DISK		; current disk number

;	jsr	load_file

	jmp	guinea_start

;	jmp	$2000			; jump to ZW

	;====================================
	; loads file specified by WHICH_LOAD
	;====================================
load_file:
	ldx	WHICH_LOAD

;	lda	which_disk_array,X
;	cmp	CURRENT_DISK
;	bne	change_disk

load_file_no_diskcheck:
	lda	load_address_array,X
	sta	load_address

	lda	track_array,X
	sta	load_track

	lda	sector_array,X
	sta	load_sector

	lda	length_array,X
	sta	load_length

	jsr	load_new

	rts


which_disk_array:
	.byte 1,1,1,1		; ???, MUSIC, ANIMATION, BACKGROUND

load_address_array:
	.byte $D0,$D0,$60,$60	; ???, MUSIC, ANIMATION, BACKGROUND

start_address:
	.byte $D0,$D0,$60,$60	; ???, MUSIC, ANIMATION, BACKGROUND

;aux_dest:
;	.byte $D0,$D0,$40,$40	; ???, MUSIC, ANIMATION, BACKGROUND

track_array:
	.byte 2,2,12,10		; ???, MUSIC, ANIMATION, BACKGROUND

sector_array:
	.byte 0,0,0,0		; ???, MUSIC, ANIMATION, BACKGROUND

length_array:
	.byte 48,48,95,10		; ???, MUSIC, ANIMATION, BACKGROUND


PT3_ENABLE_APPLE_IIC = 1

	.include	"../wait.s"

	.include	"../pt3lib/lc_detect.s"

	.include	"../wait_a_bit.s"
	.include	"../gr_fast_clear.s"
	.include	"../text_print.s"
	.include	"../gr_offsets.s"

	.include	"../pt3lib/pt3_lib_detect_model.s"
	.include	"../pt3lib/pt3_lib_mockingboard_detect.s"

        .include        "../hgr_table.s"
;	.include	"random8.s"
;	.include	"vblank.s"
	.include	"../irq_wait.s"
	.include	"../hgr_page_flip.s"
	.include	"../wait_keypress.s"
	.include	"../zx02_optim.s"
	.include	"../pt3lib/gs_interrupt.s"
	.include	"../pt3lib/hardware_detect.s"
	.include	"../hgr_clear_screen.s"

	.include	"start.s"

qload_end:

.assert (>qload_end - >qload_start) < $e , error, "loader too big"
