/* try to convert an existing bps patch to a more compact one */
/* as if patch in-place (overwriting the original) */

/* details on .bps format here: */
/*	https://github.com/blakesmith/rombp/blob/master/docs/bps_spec.md */

#define VERSION "0.1"

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <errno.h>
#include "crc32.h"

static int maxsize=0;
static int new_patch_ptr=0;

static unsigned char *patch_data;
static unsigned char *input;
static unsigned char *output;
static unsigned char *new_patch;

static int patch_ptr;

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


static int encode(uint64_t data, unsigned char *buffer, int *ptr) {

	uint8_t x;

	while(1) {
		x = data & 0x7f;
		data >>= 7;
		if (data==0) {
			buffer[*ptr]=(0x80 | x);
			(*ptr)++;
			break;
		}
		buffer[*ptr]=(x);
		(*ptr)++;
		data--;
	}
	return 0;
}


static void print_help(char *name,int version) {

	printf("\nbps_audit version %s\n",VERSION);

	if (version) exit(1);

	printf("\nUsage: %s image1 image2 patch outputfile\n\n",name);
	printf("\n");

	exit(1);
}

int main(int argc, char **argv) {

	int patch_fd,input_fd,output_fd;
	int source_size,target_size,meta_size,patch_size;
	int action,command,length,offset;
	uint32_t source_checksum,target_checksum,patch_checksum;
	int input_pointer=0,output_pointer=0,target_pointer=0;
	int changes=0;
	int c;
	struct stat stat_data;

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

	if (argc-optind<4) {
                printf("ERROR: Was expecting four filenames!\n");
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

	output=calloc(sizeof(char),maxsize);
	if (output==NULL) {
		fprintf(stderr,"Error allocating output\n");
		exit(-1);
	}

	new_patch=calloc(sizeof(char),maxsize);
	if (new_patch==NULL) {
		fprintf(stderr,"Error allocating new_patch\n");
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

	/* read expected result */
	input_fd=open(argv[optind+1],O_RDONLY);
	if (input_fd<0) {
		fprintf(stderr,"Error reading %s: %s\n",
			argv[optind+1],strerror(errno));
		exit(-1);
	}
	read(input_fd,output,maxsize);
	close(input_fd);

	/* read in patch */
	patch_fd=open(argv[optind+2],O_RDONLY);
	if (patch_fd<0) {
		fprintf(stderr,"Error opening %s\n",argv[optind+2]);
		return -1;
	}

	patch_size=read(patch_fd,patch_data,maxsize);
	if (patch_size<0) {
		fprintf(stderr,"Error reading\n");
		return -1;
	}

	close(patch_fd);

	/* copy header */
	printf("HEADER: %c%c%c%c\n",patch_data[0],patch_data[1],
				patch_data[2],patch_data[3]);

	new_patch[0]=patch_data[0];
	new_patch[1]=patch_data[1];
	new_patch[2]=patch_data[2];
	new_patch[3]=patch_data[3];

	patch_ptr=4;
	new_patch_ptr+=4;

	source_size=number_decode(patch_data,&patch_ptr);
	encode(source_size,new_patch,&new_patch_ptr);
	printf("source size: %d\n",source_size);
	target_size=number_decode(patch_data,&patch_ptr);
	encode(target_size,new_patch,&new_patch_ptr);
	printf("target size: %d\n",target_size);
	meta_size=number_decode(patch_data,&patch_ptr);
	encode(meta_size,new_patch,&new_patch_ptr);
	printf("metadata size: %d\n",meta_size);

	patch_ptr+=meta_size;
	new_patch_ptr+=meta_size;

	while(1) {
		action=number_decode(patch_data,&patch_ptr);
		encode(action,new_patch,&new_patch_ptr);

		command=action&3;
		length=(action>>2)+1;

		switch(command) {
			case 0:	/* Source Read */
				changes=0;
				printf("Source Read length=%d\n",length);
				while(length) {
					printf("\toutput[%d]=input[%d] (%x)=>(%x)\n",
						output_pointer,output_pointer,
						output[output_pointer],input[output_pointer]);
					if (output[output_pointer]!=input[output_pointer]) changes++;
					output[output_pointer]=input[output_pointer];
					output_pointer++;
					length--;
				}
				printf("\tChanges=%d\n",changes);
				break;
			case 1:	/* Target Read */
				changes=0;
				printf("Target Read length=%d\n",length);
				while(length) {
					printf("\toutput[%04x]=patch_data[%04x] (%x)=>(%x)\n",
						output_pointer,patch_ptr,
						output[output_pointer],patch_data[patch_ptr]);
					if(output[output_pointer]!=patch_data[patch_ptr]) changes++;

					new_patch[new_patch_ptr++]=patch_data[patch_ptr];
					output[output_pointer++]=patch_data[patch_ptr++];
					length--;
				}
//				patch_ptr+=length;
				printf("\tChanges=%d\n",changes);
				break;
			case 2:	/* Source Copy */
				changes=0;
				offset=number_decode(patch_data,&patch_ptr);
				encode(offset,new_patch,&new_patch_ptr);

				offset=((offset&1)?-1:1)*(offset>>1);
				input_pointer+=offset;
				printf("Source Copy: offset=%d length=%d\n",offset,length);
				while(length) {
					printf("\toutput[%04x]=input[%04x] (%x)=>(%x)\n",
						output_pointer,input_pointer,
						output[output_pointer],input[input_pointer]);
					if (output[output_pointer]!=input[input_pointer]) changes++;
					output[output_pointer++]=input[input_pointer++];
					length--;
				}
				printf("\tChanges=%d\n",changes);
				break;
			case 3:	/* Target Copy */
				changes=0;
				offset=number_decode(patch_data,&patch_ptr);
				encode(offset,new_patch,&new_patch_ptr);

				offset=((offset&1)?-1:1)*(offset>>1);
				printf("Target Copy: offset=0x%x length=%d\n",offset,length);
				target_pointer+=offset;
				while(length) {
					printf("\toutput[%04x]=output[%04x] (%x)=>(%x)\n",
						output_pointer,target_pointer,
						output[output_pointer],output[target_pointer]);
					if(output[output_pointer]==output[target_pointer]) changes++;
					output[output_pointer++]=output[target_pointer++];
					length--;
				}
				printf("\tChanges=%d\n",changes);
				break;
		}

		if (patch_ptr>=patch_size-12) break;
	}
	patch_ptr=patch_size-12;



	source_checksum=(patch_data[patch_ptr])|
			(patch_data[patch_ptr+1]<<8)|
			(patch_data[patch_ptr+2]<<16)|
			(patch_data[patch_ptr+3]<<24);
	patch_ptr+=4;
	target_checksum=(patch_data[patch_ptr])|
			(patch_data[patch_ptr+1]<<8)|
			(patch_data[patch_ptr+2]<<16)|
			(patch_data[patch_ptr+3]<<24);


	patch_ptr+=4;
	patch_checksum=(patch_data[patch_ptr])|
			(patch_data[patch_ptr+1]<<8)|
			(patch_data[patch_ptr+2]<<16)|
			(patch_data[patch_ptr+3]<<24);

	printf("Source checksum: %x\n",source_checksum);
	printf("Target checksum: %x\n",target_checksum);
	printf("Patch checksum: %x\n",patch_checksum);

	uint32_t crc;

	crc=crc32_update(input,maxsize,0);
	new_patch[new_patch_ptr]=(crc&0xff);
	new_patch[new_patch_ptr+1]=((crc>>8)&0xff);
	new_patch[new_patch_ptr+2]=((crc>>16)&0xff);
	new_patch[new_patch_ptr+3]=((crc>>24)&0xff);
	new_patch_ptr+=4;

	crc=crc32_update(output,maxsize,0);
	new_patch[new_patch_ptr]=(crc&0xff);
	new_patch[new_patch_ptr+1]=((crc>>8)&0xff);
	new_patch[new_patch_ptr+2]=((crc>>16)&0xff);
	new_patch[new_patch_ptr+3]=((crc>>24)&0xff);
	new_patch_ptr+=4;

	crc=crc32_update(patch_data,patch_ptr,0);
	new_patch[new_patch_ptr]=(crc&0xff);
	new_patch[new_patch_ptr+1]=((crc>>8)&0xff);
	new_patch[new_patch_ptr+2]=((crc>>16)&0xff);
	new_patch[new_patch_ptr+3]=((crc>>24)&0xff);
	new_patch_ptr+=4;

	/* write output */
	output_fd=open(argv[optind+3],O_WRONLY|O_CREAT|O_TRUNC,0666);
	if (output_fd<0) {
		fprintf(stderr,"Error writing file %s: %s\n",
			argv[optind+3],strerror(errno));
		exit(-1);
	}
	write(output_fd,new_patch,new_patch_ptr);
	close(output_fd);

	return 0;
}
