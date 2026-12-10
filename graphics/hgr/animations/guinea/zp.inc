;==================
;==================
; Zero Page Usage
;==================
;==================

; ZX0 decompression addresses

ZX0_src		= $00
ZX0_dst		= $02
offset		= $04
bitr		= $06
pntr		= $07
WHICH_LOAD	= $09
CURRENT_DISK	= $0A

; Zero page monitor routines addresses
; We don't use the monitor but we use some of these anyway

WNDLFT	= $20
WNDWDTH	= $21
WNDTOP	= $22
WNDBTM	= $23
CH	= $24
CV	= $25
GBASL	= $26
GBASH	= $27
BASL	= $28
BASH	= $29
H2	= $2C
V2	= $2D
MASK	= $2E
COLOR	= $30
;INVFLG	= $32

WIPEL	= $3C	; used by input for wipes?
WIPEH	= $3D

WHICH_TRACK	= $54

;==========================
; $60-$6F
;==========================

DISP_PAGE	= $6E
DRAW_PAGE	= $6F

;================================================
; $B0 ... $BF for common things, don't mess with
;================================================

FRAME           = $B8
FRAMEL		= $B8
FRAMEH		= $B9
WHICH_SLOT	= $BA		; from boot sector
SECOND_COUNTDOWN= $BB

BTC_L		= $BC
BTC_H		= $BD		; audio


; Used when sprite drawing

CURSOR_X	= $BE
CURSOR_Y	= $BF


;==============================================
; $C0-$CF available
;==============================================

WHICH           = $CE
TEMP_VOL        = $CF ; (?)

;==============================================
; $D0-$DB can re-use in each file
;==============================================

NUMBERL         = $D0
NUMBERH         = $D1
COMMAND         = $D2
LENGTHL         = $D3
LENGTHH         = $D4
TARGETL         = $D5
TARGETH         = $D6
TEMPL           = $D7
TEMPH           = $D8
 
FRAME_RATE      = $D9


PATCHL          =       $DA
PATCHH          =       $DB
INL             =       $DC
INH             =       $DD
OUTL            =       $DE
OUTH            =       $DF


;==========================
; $E0-$FD for PT3 Player
;==========================

.include "../pt3lib/pt3_lib_zp.inc"
