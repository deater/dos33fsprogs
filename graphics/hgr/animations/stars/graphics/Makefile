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

all:	\
	stars001.hgr.zx02 \
	stars002.hgr.zx02 \
	stars01_stars03_diff.inc stars03_stars05_diff.inc \
	stars05_stars07_diff.inc stars07_stars09_diff.inc \
	stars09_stars11_diff.inc stars11_stars01_diff.inc \
	stars02_stars04_diff.inc stars04_stars06_diff.inc \
	stars06_stars08_diff.inc stars08_stars10_diff.inc \
	stars10_stars12_diff.inc stars12_stars02_diff.inc

####

stars01_stars03_diff.inc:	stars001.png stars003.png
	$(PNG_TO_HGR_DIFF) stars001.png stars003.png > stars01_stars03_diff.inc

stars03_stars05_diff.inc:	stars003.png stars005.png
	$(PNG_TO_HGR_DIFF) stars003.png stars005.png > stars03_stars05_diff.inc

stars05_stars07_diff.inc:	stars005.png stars007.png
	$(PNG_TO_HGR_DIFF) stars005.png stars007.png > stars05_stars07_diff.inc

stars07_stars09_diff.inc:	stars007.png stars009.png
	$(PNG_TO_HGR_DIFF) stars007.png stars009.png > stars07_stars09_diff.inc

stars09_stars11_diff.inc:	stars009.png stars011.png
	$(PNG_TO_HGR_DIFF) stars009.png stars011.png > stars09_stars11_diff.inc

stars11_stars01_diff.inc:	stars011.png stars001.png
	$(PNG_TO_HGR_DIFF) stars011.png stars001.png > stars11_stars01_diff.inc


stars02_stars04_diff.inc:	stars002.png stars004.png
	$(PNG_TO_HGR_DIFF) stars002.png stars004.png > stars02_stars04_diff.inc

stars04_stars06_diff.inc:	stars004.png stars006.png
	$(PNG_TO_HGR_DIFF) stars004.png stars006.png > stars04_stars06_diff.inc

stars06_stars08_diff.inc:	stars006.png stars008.png
	$(PNG_TO_HGR_DIFF) stars006.png stars008.png > stars06_stars08_diff.inc

stars08_stars10_diff.inc:	stars008.png stars010.png
	$(PNG_TO_HGR_DIFF) stars008.png stars010.png > stars08_stars10_diff.inc

stars10_stars12_diff.inc:	stars010.png stars012.png
	$(PNG_TO_HGR_DIFF) stars010.png stars012.png > stars10_stars12_diff.inc

stars12_stars02_diff.inc:	stars012.png stars002.png
	$(PNG_TO_HGR_DIFF) stars012.png stars002.png > stars12_stars02_diff.inc


####

stars001.hgr.zx02:	stars001.hgr
	$(ZX02) stars001.hgr stars001.hgr.zx02

stars001.hgr:  stars001.png
	$(PNG_TO_HGR) stars001.png > stars001.hgr

####

stars002.hgr.zx02:	stars002.hgr
	$(ZX02) stars002.hgr stars002.hgr.zx02

stars002.hgr:  stars002.png
	$(PNG_TO_HGR) stars002.png > stars002.hgr

####

clean:
	rm -f *~ *.zx02 *.lst *.o *.hgr *_diff.inc

