include ../../../../Makefile.inc

DOS33 = ../../../../utils/dos33fs-utils/dos33
DOS33_RAW = ../../../../utils/dos33fs-utils/dos33_raw
EMPTY_DISK = ../../../../empty_disk/empty.dsk
TOKENIZE = ../../../../utils/asoft_basic-utils/tokenize_asoft
LINKER_SCRIPTS = ../../../../linker_scripts/
GENERATE_COMMON = ../generate_common

all:	guinea.dsk

guinea.dsk:	QBOOT QLOAD \
	MUSIC \
	ANIMATION BACKGROUND
	cp $(EMPTY_DISK) guinea.dsk
	$(DOS33_RAW) guinea.dsk 0 0 QBOOT		0 1
	$(DOS33_RAW) guinea.dsk 0 2 QBOOT		1 1
	$(DOS33_RAW) guinea.dsk 0 4 QBOOT		2 1
	$(DOS33_RAW) guinea.dsk 1 0 QLOAD		0 0
	$(DOS33_RAW) guinea.dsk 2 0 MUSIC		0 0
	$(DOS33_RAW) guinea.dsk 10 0 BACKGROUND 0 0
	$(DOS33_RAW) guinea.dsk 12 0 ANIMATION 0 0

####

ANIMATION:	animation.o
	ld65 -o ANIMATION animation.o -C $(LINKER_SCRIPTS)/apple2_6000.inc

animation.o:	animation.s \
	zp.inc ../hardware.inc qload.inc common_defines.inc \
	../sound_bars.s ../change_palette.s ../vmw_patch.s \
	graphics/gpp0102_gpp0302.patch
	ca65 -o animation.o animation.s -l animation.lst

####

BACKGROUND:	background.o
	ld65 -o BACKGROUND background.o -C $(LINKER_SCRIPTS)/apple2_6000.inc

background.o:	background.s \
	zp.inc ../hardware.inc qload.inc common_defines.inc \
	graphics/gpp001_gpp002.hgr.zx02
	ca65 -o background.o background.s -l background.lst


####

QBOOT:	qboot_sector.o
	ld65 -o QBOOT qboot_sector.o -C $(LINKER_SCRIPTS)/apple2_800.inc

qboot_sector.o:	qboot_sector.s  qboot_stage2.s
	ca65 -o qboot_sector.o qboot_sector.s -l qboot_sector.lst


####

QLOAD:	qload.o
	ld65 -o QLOAD qload.o -C $(LINKER_SCRIPTS)/apple2_1200.inc

qload.o:	zp.inc ../hardware.inc common_defines.inc music.inc qload.s \
	../gr_offsets.s \
	../wait.s \
	../wait_a_bit.s \
	../gr_fast_clear.s \
	../text_print.s \
	../hgr_table.s \
	../pt3lib/lc_detect.s \
	../pt3lib/pt3_lib_detect_model.s \
	../pt3lib/pt3_lib_mockingboard_detect.s \
	../pt3lib/pt3_lib_mockingboard_setup.s \
	../pt3lib/interrupt_handler.s \
	../pt3lib/pt3_lib_mockingboard_patch.s \
	../irq_wait.s \
	../hgr_page_flip.s \
	../hgr_clear_screen.s \
	start.s do_animation.s patches.inc
	ca65 -o qload.o qload.s -l qload.lst

####

qload.inc:	$(GENERATE_COMMON) QLOAD
	$(GENERATE_COMMON) -a 0x1200 -s load_file qload.lst > qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s detect_appleii_model qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s clear_all qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s clear_all_color qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s set_normal qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s set_inverse qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s wait qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s wait_a_bit qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s wait_50ms qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s move_and_print qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s detect_language_card qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s mockingboard_detect qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s clear_bottom qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s clear_bottoms qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s clear_screens qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s clear_top qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s zx02_full_decomp qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s zx_src_h qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s zx_src_l qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s wait_until_keypress qload.lst >> qload.inc
#	$(GENERATE_COMMON) -a 0x1200 -s hgr_draw_sprite qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s wait_50xms qload.lst >> qload.inc
#	$(GENERATE_COMMON) -a 0x1200 -s random8 qload.lst >> qload.inc
#	$(GENERATE_COMMON) -a 0x1200 -s wait_vblank qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s wait_seconds qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s wait_for_pattern qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s wait_ticks qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s hgr_page_flip qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s gr_offsets qload.lst >> qload.inc
#	$(GENERATE_COMMON) -a 0x1200 -s inc_base5 qload.lst >> qload.inc
#	$(GENERATE_COMMON) -a 0x1200 -s draw_full_dni_number qload.lst >> qload.inc
#	$(GENERATE_COMMON) -a 0x1200 -s gr_flip_page qload.lst >> qload.inc
#	$(GENERATE_COMMON) -a 0x1200 -s do_wipe_fizzle qload.lst >> qload.inc
#	$(GENERATE_COMMON) -a 0x1200 -s do_wipe_lr qload.lst >> qload.inc
#	$(GENERATE_COMMON) -a 0x1200 -s do_wipe_center qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s hgr_clear_screen qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s hgr_page1_clearscreen qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s hgr_page2_clearscreen qload.lst >> qload.inc
	$(GENERATE_COMMON) -a 0x1200 -s check_timeout qload.lst >> qload.inc


####

music.inc:	$(GENERATE_COMMON) MUSIC
	$(GENERATE_COMMON) -a 0xd000 -s pt3_init_song music.lst > music.inc
	$(GENERATE_COMMON) -a 0xd000 -s mockingboard_init music.lst >> music.inc
	$(GENERATE_COMMON) -a 0xd000 -s reset_ay_both music.lst >> music.inc
	$(GENERATE_COMMON) -a 0xd000 -s clear_ay_both music.lst >> music.inc
	$(GENERATE_COMMON) -a 0xd000 -s mockingboard_setup_interrupt music.lst >> music.inc
	$(GENERATE_COMMON) -a 0xd000 -s mockingboard_disable_interrupt music.lst >> music.inc
	$(GENERATE_COMMON) -a 0xd000 -s mockingboard_patch music.lst >> music.inc
	$(GENERATE_COMMON) -a 0xd000 -s done_pt3_irq_handler music.lst >> music.inc
	$(GENERATE_COMMON) -a 0xd000 -s PT3_LOC music.lst >> music.inc
	$(GENERATE_COMMON) -a 0xd000 -s current_pattern_smc music.lst >> music.inc
	$(GENERATE_COMMON) -a 0xd000 -s pt3_set_pattern music.lst >> music.inc
	$(GENERATE_COMMON) -a 0xd000 -s mute_ay_both music.lst >> music.inc
	$(GENERATE_COMMON) -a 0xd000 -s unmute_ay_both music.lst >> music.inc
	$(GENERATE_COMMON) -a 0xd000 -s interrupt_handler music.lst >> music.inc
#	$(GENERATE_COMMON) -a 0xd000 -s copy_to_400 music.lst >> music.inc
#	$(GENERATE_COMMON) -a 0xd000 -s copy_to_400_main music.lst >> music.inc
#	$(GENERATE_COMMON) -a 0xd000 -s copy_to_400_aux music.lst >> music.inc
#	$(GENERATE_COMMON) -a 0xd000 -s zx02_full_decomp music.lst >> music.inc
#	$(GENERATE_COMMON) -a 0xd000 -s zx02_full_decomp_aux music.lst >> music.inc
#	$(GENERATE_COMMON) -a 0xd000 -s zx02_full_decomp_main music.lst >> music.inc
#	$(GENERATE_COMMON) -a 0xd000 -s zx_src_h music.lst >> music.inc
#	$(GENERATE_COMMON) -a 0xd000 -s zx_src_l music.lst >> music.inc
#	$(GENERATE_COMMON) -a 0xd000 -s hgr_vertical_scroll_down_main music.lst >> music.inc
#	$(GENERATE_COMMON) -a 0xd000 -s hgr_vertical_scroll_down_aux music.lst >> music.inc
#	$(GENERATE_COMMON) -a 0xd000 -s hgr_vertical_scroll_up_main music.lst >> music.inc
#	$(GENERATE_COMMON) -a 0xd000 -s hgr_vertical_scroll_up_aux music.lst >> music.inc
#	$(GENERATE_COMMON) -a 0xd000 -s slow_copy_main music.lst >> music.inc
#	$(GENERATE_COMMON) -a 0xd000 -s slow_copy_aux music.lst >> music.inc
#	$(GENERATE_COMMON) -a 0xd000 -s slow_copy_A0_main music.lst >> music.inc
#	$(GENERATE_COMMON) -a 0xd000 -s slow_copy_A0_aux music.lst >> music.inc



patches.inc:	$(GENERATE_COMMON) ANIMATION MUSIC
	$(GENERATE_COMMON) -a 0x6000 -s gpp0102_gpp0302 animation.lst > patches.inc
	$(GENERATE_COMMON) -a 0x6000 -s gpp0302_gpp0304 animation.lst >> patches.inc
	$(GENERATE_COMMON) -a 0x6000 -s gpp0304_gpp0504 animation.lst >> patches.inc
	$(GENERATE_COMMON) -a 0x6000 -s gpp0504_gpp0506 animation.lst >> patches.inc
	$(GENERATE_COMMON) -a 0x6000 -s gpp0506_gpp0706 animation.lst >> patches.inc
	$(GENERATE_COMMON) -a 0x6000 -s gpp0706_gpp0708 animation.lst >> patches.inc
	$(GENERATE_COMMON) -a 0x6000 -s gpp0708_gpp0908 animation.lst >> patches.inc
	$(GENERATE_COMMON) -a 0x6000 -s gpp0908_gpp0910 animation.lst >> patches.inc
	$(GENERATE_COMMON) -a 0x6000 -s gpp0910_gpp1110 animation.lst >> patches.inc
	$(GENERATE_COMMON) -a 0x6000 -s gpp1110_gpp1112 animation.lst >> patches.inc
	$(GENERATE_COMMON) -a 0x6000 -s gpp1112_gpp1312 animation.lst >> patches.inc
	$(GENERATE_COMMON) -a 0x6000 -s gpp1312_gpp1314 animation.lst >> patches.inc
	$(GENERATE_COMMON) -a 0x6000 -s gpp1314_gpp1514 animation.lst >> patches.inc
	$(GENERATE_COMMON) -a 0x6000 -s gpp1514_gpp1516 animation.lst >> patches.inc
	$(GENERATE_COMMON) -a 0x6000 -s gpp1516_gpp1716 animation.lst >> patches.inc
	$(GENERATE_COMMON) -a 0x6000 -s gpp1716_gpp1718 animation.lst >> patches.inc
	$(GENERATE_COMMON) -a 0x6000 -s gpp1718_gpp1918 animation.lst >> patches.inc
	$(GENERATE_COMMON) -a 0x6000 -s gpp1918_gpp1920 animation.lst >> patches.inc
	$(GENERATE_COMMON) -a 0x6000 -s gpp1920_gpp2120 animation.lst >> patches.inc
	$(GENERATE_COMMON) -a 0xD000 -s gpp2120_gpp2122 music.lst >> patches.inc
	$(GENERATE_COMMON) -a 0xD000 -s gpp2122_gpp2322 music.lst >> patches.inc
	$(GENERATE_COMMON) -a 0xD000 -s gpp2322_gpp2324 music.lst >> patches.inc
	$(GENERATE_COMMON) -a 0xD000 -s gpp2324_gpp0124 music.lst >> patches.inc
	$(GENERATE_COMMON) -a 0xD000 -s gpp0124_gpp0102 music.lst >> patches.inc


####

MUSIC:	music.o
	ld65 -o MUSIC music.o -C $(LINKER_SCRIPTS)/apple2_d000.inc

music.o:	music.s zp.inc \
	music/alex_rostov_intro2.pt3 \
	../pt3lib/pt3_lib_core.s \
	../pt3lib/pt3_lib_mockingboard_detect.s \
	../pt3lib/pt3_lib_mockingboard.inc \
	../pt3lib/pt3_lib_init.s \
	../pt3lib/pt3_lib_mockingboard_setup.s \
	../pt3lib/pt3_lib_irq_handler.s
	ca65 -o music.o music.s -l music.lst

###

../generate_common:
	cd .. && make

###


clean:
	rm -f *~ *.o *.lst HELLO ANIMATION QBOOT QLOAD MUSIC BACKGROUND
	rm -f qload.inc qload2.inc music.inc music2.inc


