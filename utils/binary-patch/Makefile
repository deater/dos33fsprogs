include ../../Makefile.inc

all:	bps_patch bps_audit

###

bps_patch:	bps_patch.o
	$(CC) -o bps_patch bps_patch.o $(LFLAGS)

bps_patch.o:	bps_patch.c
	$(CC) $(CFLAGS) -c bps_patch.c

###

bps_audit:	bps_audit.o
	$(CC) -o bps_audit bps_audit.o $(LFLAGS)

bps_audit.o:	bps_audit.c
	$(CC) $(CFLAGS) -c bps_audit.c

####

clean:
	rm -f *~ *.o bps_audit bps_patch

