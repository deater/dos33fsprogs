/* try my own patching */

#define VERSION "0.1"

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <errno.h>

static int debug=0;

static int maxsize=0;
static unsigned char *input;
static unsigned char *desired;
static unsigned char *patch_data;

static int patch_ptr;



int hgr_diff_v1(unsigned char *apple2_image1,unsigned char *apple2_image2) {

	int i,j;
	int last_diff=0,diff_bytes=0;
	int diff_start=0,in_diff=0,diff_diff=0,run_length=0;
	int max_run=0,differences=0;

	for(i=0;i<8192;i++) {
		if (apple2_image1[i]!=apple2_image2[i]) {
			if (in_diff==0) {
				diff_start=i;
				in_diff=1;
				diff_diff=i-last_diff;
				last_diff=i;
			}
			else {

			}
			if (debug) {
		//		fprintf(stderr,"; Difference at $%04x (%d,%d): %02x -> %02x\n",
		//			i,hgr_addr_to_xy(i,HGR_LOOKUP_X)*7,
		//			hgr_addr_to_xy(i,HGR_LOOKUP_Y),
		//			apple2_image1[i],apple2_image2[i]);
			}
			differences++;
		}
		/* ended a diff */
		else if (in_diff) {
//			printf("Diff ended: %x %x %x\n",
//				diff_diff,diff_start,i);
			run_length=i-diff_start;

			if (run_length>254) {
				fprintf(stderr,"FIXME!  Run too big %d!\n",run_length);
				exit(-1);
			}

			printf(".byte $%02X,$%02X,$%02X",
				run_length,diff_diff&0xff,(diff_diff>>8)&0xff);

			diff_bytes+=3;

			for(j=0;j<run_length;j++) {
				printf(",$%02X",apple2_image2[i-run_length+j]);
				diff_bytes++;
			}

			printf("\n");

			in_diff=0;
		}
	}
	printf(".byte $ff\n");
	diff_bytes++;

//	print_stats(differences,diff_bytes,max_run);

	return diff_bytes;
}


/*
   v2 format:
	repeat:

		dest_offset
		0000 0000 = done

		max run length 32

			run_length

			run_length top two bits

		00 = immediate
			run_length dest_offset_add byte byte byte

		10 = run from current
			run_length dest_offset_add addrl addrh

		11 = run from other page

		merge runs together


*/


#define MAX_DIFF 31


int hgr_diff_v2(unsigned char *apple2_old,
		unsigned char *apple2_new,
		unsigned char *apple2_alt) {

	int i,j;
//	int j,k;

//	int found=0;
//	int last_diff=0;
//	int diff_start=0,in_diff=0,diff_diff=0
	int run_length=1,addr_last=-1,this_run;

	int differences=0,max_run=0,diff_bytes=0;
//	int max_diff,local_diff;

	i=0;
	while(i<8192) {

		/* If not match, find maximum diff length */

		if (apple2_old[i]!=apple2_new[i]) {
			run_length=1;
			for(j=1;j<MAX_DIFF;j++) {
				if (apple2_old[i+j]!=apple2_new[i+j]) {
					run_length=j;
				}
			}
			printf(".byte $%0X,$%0X",
				i-addr_last-1,run_length);
			diff_bytes+=2;

			for(j=0;j<run_length;j++) {
				printf(",$%0X",apple2_new[i+j]);
				differences++;
				diff_bytes++;
			}
			printf("\t; $%04X-$%04X\n",i,i+j-1);
			i+=j-1;
			addr_last=i;
		}

#if 0
			max_diff=MAX_DIFF;
			if (i+max_diff>8192) max_diff=8192-i;

			local_diff=0;
			for(k=max_diff;k>=0;k--) {
				if (apple2_old[i+k]!=apple2_new[i+k]) local_diff++;
			}

			for(k=max_diff;k>=0;k--) {
				fprintf(stderr,"%d %d %x %x\n",i,k,
					apple2_old[i+k],apple2_new[i+k]);
				if (apple2_old[i+k]!=apple2_new[i+k]) break;
			}
			max_diff=k+1;

			printf(".byte $%02x,$%02x",max_diff,0);
			for(j=0;j<max_diff;j++) {
				printf(",$%02x",apple2_new[i+j]);
			}
			printf("; diff = %d\n",local_diff);
			printf("\n");
			if (max_diff>max_run) max_run=max_diff;
			diff_bytes+=(2+max_diff);
			i+=max_diff;
		}
		else {
#endif
		i++;


	}
	printf(".byte $FF\n");
	diff_bytes++;

//	print_stats(differences,diff_bytes,max_run);

	return diff_bytes;
}


static int number_decode(unsigned char *buffer, int *ptr) {
	int data = 0, shift = 1, x;

	while(1) {
		x = buffer[*ptr]; (*ptr)++;
		data += (x & 0x7f) * shift;
		if (x & 0x80) break;
		shift <<= 7;
		data += shift;
	}
	return data;
}


int find_biggest_patch(unsigned char *input,
			int start,int length,int maxsize) {

	int i;
	int new_length=length;

	/* search before start */
	if (length<start) {

	}

	/* search after start */
	if (start+length+length>maxsize) {
		/* truncate */
		new_length=maxsize-(start+length);
		printf("Truncating to %d\n",new_length);
	}

	while(new_length>1) {

	/* search */
	i=start+length;

//	printf("Trying with start=0x%x length=%d\n",i,new_length);


	while(i+new_length<maxsize) {
		if (!memcmp(input+start,input+start+length+i,new_length)) {

			printf("\tFound a match of length %d at address %x!!!\n",
				new_length,start+length+i);
			return new_length;
		}
		i++;
	}
	new_length--;
	}
	/* If we get here no match */

	printf("\tNo match\n");
	return 1;
}

static void print_help(char *name,int version) {

	printf("\nbps_patch version %s\n",VERSION);

	if (version) exit(1);

	printf("\nUsage: %s input desired generated_patch\n\n",name);
	printf("\n");

	exit(1);
}


int main(int argc, char **argv) {

	int patch_fd,input_fd,output_fd,desired_fd;
	int input_pointer=0,desired_pointer=0;
	int differences=0;
	int c;
	struct stat stat_data;
	int first_difference=-1,last_difference=0;

	/* Parse command line arguments */
	while ( (c=getopt(argc, argv, "hv") ) != -1) {

		switch(c) {
			case 'h':
				print_help(argv[0],0);
				break;
			case 'v':
				print_help(argv[0],1);
				break;
			default:
				print_help(argv[0],0);
				break;
		}
	}

	if (argc-optind<3) {
                printf("ERROR: Was expecting three filenames!\n");
		print_help(argv[0],0);
        }

	/* open original and read it in */

	/* get size */
	if (stat(argv[optind],&stat_data)<0) {
		fprintf(stderr,"Error statting file %s: %s\n",
			argv[optind],strerror(errno));
		exit(-1);
	}

	maxsize=stat_data.st_size;

	/* allocate/clear arrays */
	input=calloc(sizeof(char),maxsize);
	if (input==NULL) {
		fprintf(stderr,"Error allocating input\n");
		exit(-1);
	}

	desired=calloc(sizeof(char),maxsize);
	if (desired==NULL) {
		fprintf(stderr,"Error allocating desired\n");
		exit(-1);
	}

	patch_data=calloc(sizeof(char),maxsize);
	if (patch_data==NULL) {
		fprintf(stderr,"Error allocating patch\n");
		exit(-1);
	}

	/* read input */
	input_fd=open(argv[optind],O_RDONLY);
	if (input_fd<0) {
		fprintf(stderr,"Error reading %s: %s\n",
			argv[optind],strerror(errno));
		exit(-1);
	}
	read(input_fd,input,maxsize);
	close(input_fd);

	/* read desired */
	desired_fd=open(argv[optind+1],O_RDONLY);
	if (desired_fd<0) {
		fprintf(stderr,"Error reading %s: %s\n",
			argv[optind+1],strerror(errno));
		exit(-1);
	}
	read(desired_fd,desired,maxsize);
	close(desired_fd);

	hgr_diff_v1(input,desired);

#if 0
	input_pointer=0;
while(1) {
	first_difference=-1;
	differences=0;
	while(1) {
		if (input[input_pointer]!=desired[input_pointer]) {
			//printf("Difference at %x!\n",input_pointer);

			if (first_difference==-1) first_difference=input_pointer;
			last_difference=input_pointer;
			differences++;
		}
		input_pointer++;
		if (input_pointer==maxsize) break;
	}

	int result;

	result=find_biggest_patch(input,first_difference,
			(last_difference-first_difference),maxsize);

	printf("%d differences, first=0x%x, last=0x%x\n",
		differences,first_difference,last_difference);

	input_pointer=first_difference+result;

	printf("New search start=0%x\n",input_pointer);

	if (input_pointer>=last_difference) break;
}

#endif

#if 0
	/* write output */
	output_fd=open(argv[optind+2],O_WRONLY|O_CREAT|O_TRUNC,0666);
	if (output_fd<0) {
		fprintf(stderr,"Error writing file %s: %s\n",
			argv[optind+2],strerror(errno));
		exit(-1);
	}
	write(output_fd,output,maxsize);
	close(output_fd);
#endif
	return 0;
}
