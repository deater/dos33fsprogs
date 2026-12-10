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

all:	GP_DATA \
	gpp001_gpp002.hgr.zx02 \
	gpp0102_gpp0302.patch gpp0302_gpp0304.patch \
	gpp0304_gpp0504.patch gpp0504_gpp0506.patch \
	gpp0506_gpp0706.patch gpp0706_gpp0708.patch \
	gpp0708_gpp0908.patch gpp0908_gpp0910.patch \
	gpp0910_gpp1110.patch gpp1110_gpp1112.patch \
	gpp1112_gpp1312.patch gpp1312_gpp1314.patch \
	gpp1314_gpp1514.patch gpp1514_gpp1516.patch \
	gpp1516_gpp1716.patch gpp1716_gpp1718.patch \
	gpp1718_gpp1918.patch gpp1918_gpp1920.patch \
	gpp1920_gpp2120.patch gpp2120_gpp2122.patch \
	gpp2122_gpp2322.patch gpp2322_gpp2324.patch \
	gpp2324_gpp0124.patch gpp0124_gpp0102.patch

####

GP_DATA:  gp_data.o
	ld65 -o GP_DATA gp_data.o -C $(LINKER_SCRIPTS)/apple2_800.inc

gp_data.o: gp_data.s \
	gpp0102_gpp0302.patch gpp0302_gpp0304.patch \
	gpp0304_gpp0504.patch gpp0504_gpp0506.patch \
	gpp0506_gpp0706.patch gpp0706_gpp0708.patch \
	gpp0708_gpp0908.patch gpp0908_gpp0910.patch \
	gpp0910_gpp1110.patch gpp1110_gpp1112.patch \
	gpp1112_gpp1312.patch gpp1312_gpp1314.patch \
	gpp1314_gpp1514.patch gpp1514_gpp1516.patch \
	gpp1516_gpp1716.patch gpp1716_gpp1718.patch \
	gpp1718_gpp1918.patch gpp1918_gpp1920.patch \
	gpp1920_gpp2120.patch gpp2120_gpp2122.patch \
	gpp2122_gpp2322.patch gpp2322_gpp2324.patch \
	gpp2324_gpp0124.patch gpp0124_gpp0102.patch
	ca65 -o gp_data.o gp_data.s -l gp_data.lst


#####

gpp0102_gpp0302.patch:	gpp001_gpp002.hgr gpp003_gpp002.hgr
	$(VMW_DIFF) gpp001_gpp002.hgr gpp003_gpp002.hgr gpp0102_gpp0302.patch

gpp0302_gpp0304.patch:	gpp003_gpp002.hgr gpp003_gpp004.hgr
	$(VMW_DIFF) gpp003_gpp002.hgr gpp003_gpp004.hgr gpp0302_gpp0304.patch

gpp0304_gpp0504.patch:	gpp003_gpp004.hgr gpp005_gpp004.hgr
	$(VMW_DIFF) gpp003_gpp004.hgr gpp005_gpp004.hgr gpp0304_gpp0504.patch

gpp0504_gpp0506.patch:	gpp005_gpp004.hgr gpp005_gpp006.hgr
	$(VMW_DIFF) gpp005_gpp004.hgr gpp005_gpp006.hgr gpp0504_gpp0506.patch

gpp0506_gpp0706.patch:	gpp005_gpp006.hgr gpp007_gpp006.hgr
	$(VMW_DIFF) gpp005_gpp006.hgr gpp007_gpp006.hgr gpp0506_gpp0706.patch

gpp0706_gpp0708.patch:	gpp007_gpp006.hgr gpp007_gpp008.hgr
	$(VMW_DIFF) gpp007_gpp006.hgr gpp007_gpp008.hgr gpp0706_gpp0708.patch

gpp0708_gpp0908.patch:	gpp007_gpp008.hgr gpp009_gpp008.hgr
	$(VMW_DIFF) gpp007_gpp008.hgr gpp009_gpp008.hgr gpp0708_gpp0908.patch

gpp0908_gpp0910.patch:	gpp009_gpp008.hgr gpp009_gpp010.hgr
	$(VMW_DIFF) gpp009_gpp008.hgr gpp009_gpp010.hgr gpp0908_gpp0910.patch

gpp0910_gpp1110.patch:	gpp009_gpp010.hgr gpp011_gpp010.hgr
	$(VMW_DIFF) gpp009_gpp010.hgr gpp011_gpp010.hgr gpp0910_gpp1110.patch

gpp1110_gpp1112.patch:	gpp011_gpp010.hgr gpp011_gpp012.hgr
	$(VMW_DIFF) gpp011_gpp010.hgr gpp011_gpp012.hgr gpp1110_gpp1112.patch

gpp1112_gpp1312.patch:	gpp011_gpp012.hgr gpp013_gpp012.hgr
	$(VMW_DIFF) gpp011_gpp012.hgr gpp013_gpp012.hgr gpp1112_gpp1312.patch

gpp1312_gpp1314.patch:	gpp013_gpp012.hgr gpp013_gpp014.hgr
	$(VMW_DIFF) gpp013_gpp012.hgr gpp013_gpp014.hgr gpp1312_gpp1314.patch

gpp1314_gpp1514.patch:	gpp013_gpp014.hgr gpp015_gpp014.hgr
	$(VMW_DIFF) gpp013_gpp014.hgr gpp015_gpp014.hgr gpp1314_gpp1514.patch

gpp1514_gpp1516.patch:	gpp015_gpp014.hgr gpp015_gpp016.hgr
	$(VMW_DIFF) gpp015_gpp014.hgr gpp015_gpp016.hgr gpp1514_gpp1516.patch

gpp1516_gpp1716.patch:	gpp015_gpp016.hgr gpp017_gpp016.hgr
	$(VMW_DIFF) gpp015_gpp016.hgr gpp017_gpp016.hgr gpp1516_gpp1716.patch

gpp1716_gpp1718.patch:	gpp017_gpp016.hgr gpp017_gpp018.hgr
	$(VMW_DIFF) gpp017_gpp016.hgr gpp017_gpp018.hgr gpp1716_gpp1718.patch

gpp1718_gpp1918.patch:	gpp017_gpp018.hgr gpp019_gpp018.hgr
	$(VMW_DIFF) gpp017_gpp018.hgr gpp019_gpp018.hgr gpp1718_gpp1918.patch

gpp1918_gpp1920.patch:	gpp019_gpp018.hgr gpp019_gpp020.hgr
	$(VMW_DIFF) gpp019_gpp018.hgr gpp019_gpp020.hgr gpp1918_gpp1920.patch

gpp1920_gpp2120.patch:	gpp019_gpp020.hgr gpp021_gpp020.hgr
	$(VMW_DIFF) gpp019_gpp020.hgr gpp021_gpp020.hgr gpp1920_gpp2120.patch

gpp2120_gpp2122.patch:	gpp021_gpp020.hgr gpp021_gpp022.hgr
	$(VMW_DIFF) gpp021_gpp020.hgr gpp021_gpp022.hgr gpp2120_gpp2122.patch

gpp2122_gpp2322.patch:	gpp021_gpp022.hgr gpp023_gpp022.hgr
	$(VMW_DIFF) gpp021_gpp022.hgr gpp023_gpp022.hgr gpp2122_gpp2322.patch

gpp2322_gpp2324.patch:	gpp023_gpp022.hgr gpp023_gpp024.hgr
	$(VMW_DIFF) gpp023_gpp022.hgr gpp023_gpp024.hgr gpp2322_gpp2324.patch

gpp2324_gpp0124.patch:	gpp023_gpp024.hgr gpp001_gpp024.hgr
	$(VMW_DIFF) gpp023_gpp024.hgr gpp001_gpp024.hgr gpp2324_gpp0124.patch

gpp0124_gpp0102.patch:	gpp001_gpp024.hgr gpp001_gpp002.hgr
	$(VMW_DIFF) gpp001_gpp024.hgr gpp001_gpp002.hgr gpp0124_gpp0102.patch


####

gpp001_gpp002.hgr.zx02:	gpp001_gpp002.hgr
	$(ZX02) gpp001_gpp002.hgr gpp001_gpp002.hgr.zx02

####

gpp001_gpp002.hgr:	a2_gpp001.hgr a2_gpp002.hgr
	cat a2_gpp001.hgr > gpp001_gpp002.hgr
	cat a2_gpp002.hgr >> gpp001_gpp002.hgr

gpp003_gpp002.hgr:	a2_gpp003.hgr a2_gpp002.hgr
	cat a2_gpp003.hgr > gpp003_gpp002.hgr
	cat a2_gpp002.hgr >> gpp003_gpp002.hgr

gpp003_gpp004.hgr:	a2_gpp003.hgr a2_gpp004.hgr
	cat a2_gpp003.hgr > gpp003_gpp004.hgr
	cat a2_gpp004.hgr >> gpp003_gpp004.hgr

gpp005_gpp004.hgr:	a2_gpp005.hgr a2_gpp004.hgr
	cat a2_gpp005.hgr > gpp005_gpp004.hgr
	cat a2_gpp004.hgr >> gpp005_gpp004.hgr

gpp005_gpp006.hgr:	a2_gpp005.hgr a2_gpp006.hgr
	cat a2_gpp005.hgr > gpp005_gpp006.hgr
	cat a2_gpp006.hgr >> gpp005_gpp006.hgr

gpp007_gpp006.hgr:	a2_gpp007.hgr a2_gpp006.hgr
	cat a2_gpp007.hgr > gpp007_gpp006.hgr
	cat a2_gpp006.hgr >> gpp007_gpp006.hgr

gpp007_gpp008.hgr:	a2_gpp007.hgr a2_gpp008.hgr
	cat a2_gpp007.hgr > gpp007_gpp008.hgr
	cat a2_gpp008.hgr >> gpp007_gpp008.hgr

gpp009_gpp008.hgr:	a2_gpp009.hgr a2_gpp008.hgr
	cat a2_gpp009.hgr > gpp009_gpp008.hgr
	cat a2_gpp008.hgr >> gpp009_gpp008.hgr

gpp009_gpp010.hgr:	a2_gpp009.hgr a2_gpp010.hgr
	cat a2_gpp009.hgr > gpp009_gpp010.hgr
	cat a2_gpp010.hgr >> gpp009_gpp010.hgr

gpp011_gpp010.hgr:	a2_gpp011.hgr a2_gpp010.hgr
	cat a2_gpp011.hgr > gpp011_gpp010.hgr
	cat a2_gpp010.hgr >> gpp011_gpp010.hgr

gpp011_gpp012.hgr:	a2_gpp011.hgr a2_gpp012.hgr
	cat a2_gpp011.hgr > gpp011_gpp012.hgr
	cat a2_gpp012.hgr >> gpp011_gpp012.hgr

gpp013_gpp012.hgr:	a2_gpp013.hgr a2_gpp012.hgr
	cat a2_gpp013.hgr > gpp013_gpp012.hgr
	cat a2_gpp012.hgr >> gpp013_gpp012.hgr

gpp013_gpp014.hgr:	a2_gpp013.hgr a2_gpp014.hgr
	cat a2_gpp013.hgr > gpp013_gpp014.hgr
	cat a2_gpp014.hgr >> gpp013_gpp014.hgr

gpp015_gpp014.hgr:	a2_gpp015.hgr a2_gpp014.hgr
	cat a2_gpp015.hgr > gpp015_gpp014.hgr
	cat a2_gpp014.hgr >> gpp015_gpp014.hgr

gpp015_gpp016.hgr:	a2_gpp015.hgr a2_gpp016.hgr
	cat a2_gpp015.hgr > gpp015_gpp016.hgr
	cat a2_gpp016.hgr >> gpp015_gpp016.hgr

gpp017_gpp016.hgr:	a2_gpp017.hgr a2_gpp016.hgr
	cat a2_gpp017.hgr > gpp017_gpp016.hgr
	cat a2_gpp016.hgr >> gpp017_gpp016.hgr

gpp017_gpp018.hgr:	a2_gpp017.hgr a2_gpp018.hgr
	cat a2_gpp017.hgr > gpp017_gpp018.hgr
	cat a2_gpp018.hgr >> gpp017_gpp018.hgr

gpp019_gpp018.hgr:	a2_gpp019.hgr a2_gpp018.hgr
	cat a2_gpp019.hgr > gpp019_gpp018.hgr
	cat a2_gpp018.hgr >> gpp019_gpp018.hgr

gpp019_gpp020.hgr:	a2_gpp019.hgr a2_gpp020.hgr
	cat a2_gpp019.hgr > gpp019_gpp020.hgr
	cat a2_gpp020.hgr >> gpp019_gpp020.hgr

gpp021_gpp020.hgr:	a2_gpp021.hgr a2_gpp020.hgr
	cat a2_gpp021.hgr > gpp021_gpp020.hgr
	cat a2_gpp020.hgr >> gpp021_gpp020.hgr

gpp021_gpp022.hgr:	a2_gpp021.hgr a2_gpp022.hgr
	cat a2_gpp021.hgr > gpp021_gpp022.hgr
	cat a2_gpp022.hgr >> gpp021_gpp022.hgr

gpp023_gpp022.hgr:	a2_gpp023.hgr a2_gpp022.hgr
	cat a2_gpp023.hgr > gpp023_gpp022.hgr
	cat a2_gpp022.hgr >> gpp023_gpp022.hgr

gpp023_gpp024.hgr:	a2_gpp023.hgr a2_gpp024.hgr
	cat a2_gpp023.hgr > gpp023_gpp024.hgr
	cat a2_gpp024.hgr >> gpp023_gpp024.hgr

gpp001_gpp024.hgr:	a2_gpp001.hgr a2_gpp024.hgr
	cat a2_gpp001.hgr > gpp001_gpp024.hgr
	cat a2_gpp024.hgr >> gpp001_gpp024.hgr




#########################################################

a2_gpp001.hgr:  a2_gpp001.png
	$(PNG_TO_HGR) a2_gpp001.png > a2_gpp001.hgr

a2_gpp002.hgr:  a2_gpp002.png
	$(PNG_TO_HGR) a2_gpp002.png > a2_gpp002.hgr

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
	rm -f *~ *.zx02 *.lst *.o *.hgr *_diff.inc *.bps *.patch

