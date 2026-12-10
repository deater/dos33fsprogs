include ../../../../../Makefile.inc

ZX02 = ~/research/6502_compression/zx02.git/build/zx02 -f
PNG_TO_HGR = ../../../../../utils/hgr-utils/png2hgr
PNG_TO_DHGR = ../../../../../utils/hgr-utils/png2dhgr
PNG_TO_DHGR_RAW = ../../../../../utils/hgr-utils/png2dhgr_raw
PNG_TO_DHGR4 = ../../../../../utils/hgr-utils/png2dhgr4
PNG2GR = ../../../../../utils/gr-utils/png2gr
HGR_SPRITE = ../../../../../utils/hgr-utils/hgr_make_sprite
LINKER_SCRIPTS = ../../../../../linker_scripts/
PNG_TO_HGR_DIFF = ../../../../../utils/hgr-utils/png2hgr_diff -w1
FLIPS = ~/research/diff/Flips/flips -b -c
VMW_DIFF = ../../../../../utils/binary-patch/vmw_diff

all:	\
	a2_gpp001.hgr.zx02 \
	a2_gpp002.hgr.zx02 \
	a2_gpp003.hgr.zx02 \
	gpp01_gpp03_diff.inc \
	gpp01_gpp03.bps \
	gpp01_gpp03.vmw

#gpp03_gpp05_diff.inc \
#	gpp05_gpp07_diff.inc gpp07_gpp09_diff.inc \
#	gpp09_gpp11_diff.inc gpp11_gpp13_diff.inc \
#	gpp13_gpp15_diff.inc gpp15_gpp17_diff.inc \
#	gpp17_gpp19_diff.inc gpp19_gpp21_diff.inc \
#	gpp21_gpp23_diff.inc gpp23_gpp01_diff.inc \
#	gpp02_gpp04_diff.inc gpp04_gpp06_diff.inc \
#	gpp06_gpp08_diff.inc gpp08_gpp10_diff.inc \
#	gpp10_gpp12_diff.inc gpp12_gpp14_diff.inc \
#	gpp14_gpp16_diff.inc gpp16_gpp18_diff.inc \
#	gpp18_gpp20_diff.inc gpp20_gpp22_diff.inc \
#	gpp22_gpp24_diff.inc gpp24_gpp02_diff.inc \
#	gpp01_gpp03.bps gpp03_gpp05.bps \
#	gpp05_gpp07.bps gpp07_gpp09.bps \
#	gpp09_gpp11.bps gpp11_gpp13.bps \
#	gpp13_gpp15.bps gpp15_gpp17.bps \
#	gpp17_gpp19.bps gpp19_gpp21.bps \
#	gpp21_gpp23.bps gpp23_gpp01.bps \
#	gpp02_gpp04.bps gpp04_gpp06.bps \
#	gpp06_gpp08.bps gpp08_gpp10.bps \
#	gpp10_gpp12.bps gpp12_gpp14.bps \
#	gpp14_gpp16.bps gpp16_gpp18.bps \
#	gpp18_gpp20.bps gpp20_gpp22.bps \
#	gpp22_gpp24.bps gpp24_gpp02.bps \
#	bps_patch

#CC = gcc
#CFLAGS = -Wall -O2
#LFLAGS =

####

gpp01_gpp03_diff.inc:	a2_gpp001.png a2_gpp003.png
	$(PNG_TO_HGR_DIFF) a2_gpp001.png a2_gpp003.png > gpp01_gpp03_diff.inc

gpp03_gpp05_diff.inc:	a2_gpp003.png a2_gpp005.png
	$(PNG_TO_HGR_DIFF) a2_gpp003.png a2_gpp005.png > gpp03_gpp05_diff.inc

gpp05_gpp07_diff.inc:	a2_gpp005.png a2_gpp007.png
	$(PNG_TO_HGR_DIFF) a2_gpp005.png a2_gpp007.png > gpp05_gpp07_diff.inc

gpp07_gpp09_diff.inc:	a2_gpp007.png a2_gpp009.png
	$(PNG_TO_HGR_DIFF) a2_gpp007.png a2_gpp009.png > gpp07_gpp09_diff.inc

gpp09_gpp11_diff.inc:	a2_gpp009.png a2_gpp011.png
	$(PNG_TO_HGR_DIFF) a2_gpp009.png a2_gpp011.png > gpp09_gpp11_diff.inc

gpp11_gpp13_diff.inc:	a2_gpp011.png a2_gpp013.png
	$(PNG_TO_HGR_DIFF) a2_gpp011.png a2_gpp013.png > gpp11_gpp13_diff.inc

gpp13_gpp15_diff.inc:	a2_gpp013.png a2_gpp015.png
	$(PNG_TO_HGR_DIFF) a2_gpp013.png a2_gpp015.png > gpp13_gpp15_diff.inc

gpp15_gpp17_diff.inc:	a2_gpp015.png a2_gpp017.png
	$(PNG_TO_HGR_DIFF) a2_gpp015.png a2_gpp017.png > gpp15_gpp17_diff.inc

gpp17_gpp19_diff.inc:	a2_gpp017.png a2_gpp019.png
	$(PNG_TO_HGR_DIFF) a2_gpp017.png a2_gpp019.png > gpp17_gpp19_diff.inc

gpp19_gpp21_diff.inc:	a2_gpp019.png a2_gpp021.png
	$(PNG_TO_HGR_DIFF) a2_gpp019.png a2_gpp021.png > gpp19_gpp21_diff.inc

gpp21_gpp23_diff.inc:	a2_gpp021.png a2_gpp023.png
	$(PNG_TO_HGR_DIFF) a2_gpp021.png a2_gpp023.png > gpp21_gpp23_diff.inc

gpp23_gpp01_diff.inc:	a2_gpp023.png a2_gpp001.png
	$(PNG_TO_HGR_DIFF) a2_gpp023.png a2_gpp001.png > gpp23_gpp01_diff.inc



gpp02_gpp04_diff.inc:	a2_gpp002.png a2_gpp004.png
	$(PNG_TO_HGR_DIFF) a2_gpp002.png a2_gpp004.png > gpp02_gpp04_diff.inc

gpp04_gpp06_diff.inc:	a2_gpp004.png a2_gpp006.png
	$(PNG_TO_HGR_DIFF) a2_gpp004.png a2_gpp006.png > gpp04_gpp06_diff.inc

gpp06_gpp08_diff.inc:	a2_gpp006.png a2_gpp008.png
	$(PNG_TO_HGR_DIFF) a2_gpp006.png a2_gpp008.png > gpp06_gpp08_diff.inc

gpp08_gpp10_diff.inc:	a2_gpp008.png a2_gpp010.png
	$(PNG_TO_HGR_DIFF) a2_gpp008.png a2_gpp010.png > gpp08_gpp10_diff.inc

gpp10_gpp12_diff.inc:	a2_gpp010.png a2_gpp012.png
	$(PNG_TO_HGR_DIFF) a2_gpp010.png a2_gpp012.png > gpp10_gpp12_diff.inc

gpp12_gpp14_diff.inc:	a2_gpp012.png a2_gpp014.png
	$(PNG_TO_HGR_DIFF) a2_gpp012.png a2_gpp014.png > gpp12_gpp14_diff.inc

gpp14_gpp16_diff.inc:	a2_gpp014.png a2_gpp016.png
	$(PNG_TO_HGR_DIFF) a2_gpp014.png a2_gpp016.png > gpp14_gpp16_diff.inc

gpp16_gpp18_diff.inc:	a2_gpp016.png a2_gpp018.png
	$(PNG_TO_HGR_DIFF) a2_gpp016.png a2_gpp018.png > gpp16_gpp18_diff.inc

gpp18_gpp20_diff.inc:	a2_gpp018.png a2_gpp020.png
	$(PNG_TO_HGR_DIFF) a2_gpp018.png a2_gpp020.png > gpp18_gpp20_diff.inc

gpp20_gpp22_diff.inc:	a2_gpp020.png a2_gpp022.png
	$(PNG_TO_HGR_DIFF) a2_gpp020.png a2_gpp022.png > gpp20_gpp22_diff.inc

gpp22_gpp24_diff.inc:	a2_gpp022.png a2_gpp024.png
	$(PNG_TO_HGR_DIFF) a2_gpp022.png a2_gpp024.png > gpp22_gpp24_diff.inc

gpp24_gpp02_diff.inc:	a2_gpp024.png a2_gpp002.png
	$(PNG_TO_HGR_DIFF) a2_gpp024.png a2_gpp002.png > gpp24_gpp02_diff.inc









####

a2_gpp001.hgr.zx02:	a2_gpp001.hgr
	$(ZX02) a2_gpp001.hgr a2_gpp001.hgr.zx02

a2_gpp001.hgr:  a2_gpp001.png
	$(PNG_TO_HGR) a2_gpp001.png > a2_gpp001.hgr

####

a2_gpp002.hgr.zx02:	a2_gpp002.hgr
	$(ZX02) a2_gpp002.hgr a2_gpp002.hgr.zx02

a2_gpp002.hgr:  a2_gpp002.png
	$(PNG_TO_HGR) a2_gpp002.png > a2_gpp002.hgr

####


a2_gpp003.hgr.zx02:	a2_gpp003.hgr
	$(ZX02) a2_gpp003.hgr a2_gpp003.hgr.zx02


####

gpp01_gpp03.vmw:	a2_gpp001.hgr a2_gpp003.hgr
	$(VMW_DIFF) a2_gpp001.hgr a2_gpp003.hgr gpp01_gpp03.vmw

####

gpp01_gpp03.bps:	a2_gpp001.hgr a2_gpp003.hgr
	$(FLIPS) a2_gpp001.hgr a2_gpp003.hgr gpp01_gpp03.bps

gpp03_gpp05.bps:	a2_gpp003.hgr a2_gpp005.hgr
	$(FLIPS) a2_gpp003.hgr a2_gpp005.hgr gpp03_gpp05.bps

gpp05_gpp07.bps:	a2_gpp005.hgr a2_gpp007.hgr
	$(FLIPS) a2_gpp005.hgr a2_gpp007.hgr gpp05_gpp07.bps

gpp07_gpp09.bps:	a2_gpp007.hgr a2_gpp009.hgr
	$(FLIPS) a2_gpp007.hgr a2_gpp009.hgr gpp07_gpp09.bps

gpp09_gpp11.bps:	a2_gpp009.hgr a2_gpp011.hgr
	$(FLIPS) a2_gpp009.hgr a2_gpp011.hgr gpp09_gpp11.bps

gpp11_gpp13.bps:	a2_gpp011.hgr a2_gpp013.hgr
	$(FLIPS) a2_gpp011.hgr a2_gpp013.hgr gpp11_gpp13.bps

gpp13_gpp15.bps:	a2_gpp013.hgr a2_gpp015.hgr
	$(FLIPS) a2_gpp013.hgr a2_gpp015.hgr gpp13_gpp15.bps

gpp15_gpp17.bps:	a2_gpp015.hgr a2_gpp017.hgr
	$(FLIPS) a2_gpp015.hgr a2_gpp017.hgr gpp15_gpp17.bps

gpp17_gpp19.bps:	a2_gpp017.hgr a2_gpp019.hgr
	$(FLIPS) a2_gpp017.hgr a2_gpp019.hgr gpp17_gpp19.bps

gpp19_gpp21.bps:	a2_gpp019.hgr a2_gpp021.hgr
	$(FLIPS) a2_gpp019.hgr a2_gpp021.hgr gpp19_gpp21.bps

gpp21_gpp23.bps:	a2_gpp021.hgr a2_gpp023.hgr
	$(FLIPS) a2_gpp021.hgr a2_gpp023.hgr gpp21_gpp23.bps

gpp23_gpp01.bps:	a2_gpp023.hgr a2_gpp001.hgr
	$(FLIPS) a2_gpp023.hgr a2_gpp001.hgr gpp23_gpp01.bps

####################

gpp02_gpp04.bps:	a2_gpp002.hgr a2_gpp004.hgr
	$(FLIPS) a2_gpp002.hgr a2_gpp004.hgr gpp02_gpp04.bps

gpp04_gpp06.bps:	a2_gpp004.hgr a2_gpp006.hgr
	$(FLIPS) a2_gpp004.hgr a2_gpp006.hgr gpp04_gpp06.bps

gpp06_gpp08.bps:	a2_gpp006.hgr a2_gpp008.hgr
	$(FLIPS) a2_gpp006.hgr a2_gpp008.hgr gpp06_gpp08.bps

gpp08_gpp10.bps:	a2_gpp008.hgr a2_gpp010.hgr
	$(FLIPS) a2_gpp008.hgr a2_gpp010.hgr gpp08_gpp10.bps

gpp10_gpp12.bps:	a2_gpp010.hgr a2_gpp012.hgr
	$(FLIPS) a2_gpp010.hgr a2_gpp012.hgr gpp10_gpp12.bps

gpp12_gpp14.bps:	a2_gpp012.hgr a2_gpp014.hgr
	$(FLIPS) a2_gpp012.hgr a2_gpp014.hgr gpp12_gpp14.bps

gpp14_gpp16.bps:	a2_gpp014.hgr a2_gpp016.hgr
	$(FLIPS) a2_gpp014.hgr a2_gpp016.hgr gpp14_gpp16.bps

gpp16_gpp18.bps:	a2_gpp016.hgr a2_gpp018.hgr
	$(FLIPS) a2_gpp016.hgr a2_gpp018.hgr gpp16_gpp18.bps

gpp18_gpp20.bps:	a2_gpp018.hgr a2_gpp020.hgr
	$(FLIPS) a2_gpp018.hgr a2_gpp020.hgr gpp18_gpp20.bps

gpp20_gpp22.bps:	a2_gpp020.hgr a2_gpp022.hgr
	$(FLIPS) a2_gpp020.hgr a2_gpp022.hgr gpp20_gpp22.bps

gpp22_gpp24.bps:	a2_gpp022.hgr a2_gpp024.hgr
	$(FLIPS) a2_gpp022.hgr a2_gpp024.hgr gpp22_gpp24.bps

gpp24_gpp02.bps:	a2_gpp024.hgr a2_gpp002.hgr
	$(FLIPS) a2_gpp024.hgr a2_gpp002.hgr gpp24_gpp02.bps








#########################################################

a2_gpp003.hgr:  a2_gpp003.png
	$(PNG_TO_HGR) a2_gpp003.png > a2_gpp003.hgr

a2_gpp004.hgr:  a2_gpp004.png
	$(PNG_TO_HGR) a2_gpp004.png > a2_gpp004.hgr

a2_gpp005.hgr:  a2_gpp005.png
	$(PNG_TO_HGR) a2_gpp005.png > a2_gpp005.hgr

a2_gpp006.hgr:  a2_gpp006.png
	$(PNG_TO_HGR) a2_gpp006.png > a2_gpp006.hgr

a2_gpp007.hgr:  a2_gpp007.png
	$(PNG_TO_HGR) a2_gpp007.png > a2_gpp007.hgr

a2_gpp008.hgr:  a2_gpp008.png
	$(PNG_TO_HGR) a2_gpp008.png > a2_gpp008.hgr

a2_gpp009.hgr:  a2_gpp009.png
	$(PNG_TO_HGR) a2_gpp009.png > a2_gpp009.hgr

a2_gpp010.hgr:  a2_gpp010.png
	$(PNG_TO_HGR) a2_gpp010.png > a2_gpp010.hgr

a2_gpp011.hgr:  a2_gpp011.png
	$(PNG_TO_HGR) a2_gpp011.png > a2_gpp011.hgr

a2_gpp012.hgr:  a2_gpp012.png
	$(PNG_TO_HGR) a2_gpp012.png > a2_gpp012.hgr

a2_gpp013.hgr:  a2_gpp013.png
	$(PNG_TO_HGR) a2_gpp013.png > a2_gpp013.hgr

a2_gpp014.hgr:  a2_gpp014.png
	$(PNG_TO_HGR) a2_gpp014.png > a2_gpp014.hgr

a2_gpp015.hgr:  a2_gpp015.png
	$(PNG_TO_HGR) a2_gpp015.png > a2_gpp015.hgr

a2_gpp016.hgr:  a2_gpp016.png
	$(PNG_TO_HGR) a2_gpp016.png > a2_gpp016.hgr

a2_gpp017.hgr:  a2_gpp017.png
	$(PNG_TO_HGR) a2_gpp017.png > a2_gpp017.hgr

a2_gpp018.hgr:  a2_gpp018.png
	$(PNG_TO_HGR) a2_gpp018.png > a2_gpp018.hgr

a2_gpp019.hgr:  a2_gpp019.png
	$(PNG_TO_HGR) a2_gpp019.png > a2_gpp019.hgr

a2_gpp020.hgr:  a2_gpp020.png
	$(PNG_TO_HGR) a2_gpp020.png > a2_gpp020.hgr

a2_gpp021.hgr:  a2_gpp021.png
	$(PNG_TO_HGR) a2_gpp021.png > a2_gpp021.hgr

a2_gpp022.hgr:  a2_gpp022.png
	$(PNG_TO_HGR) a2_gpp022.png > a2_gpp022.hgr

a2_gpp023.hgr:  a2_gpp023.png
	$(PNG_TO_HGR) a2_gpp023.png > a2_gpp023.hgr

a2_gpp024.hgr:  a2_gpp024.png
	$(PNG_TO_HGR) a2_gpp024.png > a2_gpp024.hgr


####

clean:
	rm -f *~ *.zx02 *.lst *.o *.hgr *_diff.inc

