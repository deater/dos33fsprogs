include ../../Makefile.inc

all:	bps_patch bps_audit bps_inplace bps_copy vmw_diff vmw_patch

###

bps_patch:	bps_patch.o
	$(CC) -o bps_patch bps_patch.o $(LFLAGS)

bps_patch.o:	bps_patch.c
	$(CC) $(CFLAGS) -c bps_patch.c

###

vmw_patch:	vmw_patch.o
	$(CC) -o vmw_patch vmw_patch.o $(LFLAGS)

vmw_patch.o:	vmw_patch.c
	$(CC) $(CFLAGS) -c vmw_patch.c

###

vmw_diff:	vmw_diff.o
	$(CC) -o vmw_diff vmw_diff.o $(LFLAGS)

vmw_diff.o:	vmw_diff.c
	$(CC) $(CFLAGS) -c vmw_diff.c



###

bps_audit:	bps_audit.o
	$(CC) -o bps_audit bps_audit.o $(LFLAGS)

bps_audit.o:	bps_audit.c
	$(CC) $(CFLAGS) -c bps_audit.c


###

bps_inplace:	bps_inplace.o crc32.o
	$(CC) -o bps_inplace bps_inplace.o crc32.o $(LFLAGS)

bps_inplace.o:	bps_inplace.c
	$(CC) $(CFLAGS) -c bps_inplace.c


###


bps_copy:	bps_copy.o crc32.o
	$(CC) -o bps_copy bps_copy.o crc32.o $(LFLAGS)

bps_copy.o:	bps_copy.c
	$(CC) $(CFLAGS) -c bps_copy.c


###


crc32.o:	crc32.c
	$(CC) $(CFLAGS) -c crc32.c

####

clean:
	rm -f *~ *.o bps_audit bps_patch bps_inplace bps_copy vmw_patch vmw_diff

