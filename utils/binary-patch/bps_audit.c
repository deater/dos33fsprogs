// details on .bps format here:
//	https://github.com/blakesmith/rombp/blob/master/docs/bps_spec.md

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdint.h>
#include <string.h>

#define MAXSIZE	8192

static unsigned char patch_data[MAXSIZE];
static unsigned char input[MAXSIZE];
static unsigned char output[MAXSIZE];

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

int main(int argc, char **argv) {

	int patch_fd,input_fd,output_fd;
	int source_size,target_size,meta_size,patch_size;
	int action,command,length,offset;
	uint32_t source_checksum,target_checksum,patch_checksum;
	int input_pointer=0,output_pointer=0,target_pointer=0;
	int changes=0;

	if (argc<2) {
		fprintf(stderr,"Need one arg\n");
		return -1;
	}

	memset(input,0,MAXSIZE);
	memset(output,0,MAXSIZE);

	/* read input */
	input_fd=open("a2_gpp001.hgr",O_RDONLY);
	read(input_fd,input,MAXSIZE);
	read(input_fd,output,MAXSIZE);
	close(input_fd);

	/* read in patch */
	patch_fd=open(argv[1],O_RDONLY);
	if (patch_fd<0) {
		fprintf(stderr,"Error opening %s\n",argv[1]);
		return -1;
	}

	patch_size=read(patch_fd,patch_data,MAXSIZE);
	if (patch_size<0) {
		fprintf(stderr,"Error reading\n");
		return -1;
	}

	close(patch_fd);

	printf("HEADER: %c%c%c%c\n",patch_data[0],patch_data[1],
				patch_data[2],patch_data[3]);

	patch_ptr=4;

	source_size=number_decode(patch_data,&patch_ptr);
	printf("source size: %d\n",source_size);
	target_size=number_decode(patch_data,&patch_ptr);
	printf("target size: %d\n",target_size);
	meta_size=number_decode(patch_data,&patch_ptr);
	printf("metadata size: %d\n",meta_size);

	patch_ptr+=meta_size;

//	length=3;
//	while(length--) {
//		printf("%d \n",length);
//	}

//	length=3;
//	while(length) {
//		printf("%d \n",length);
//		length--;
//	}

//	return 1;

	while(1) {
		action=number_decode(patch_data,&patch_ptr);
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
					output[output_pointer++]=patch_data[patch_ptr++];
					length--;
				}
//				patch_ptr+=length;
				printf("\tChanges=%d\n",changes);
				break;
			case 2:	/* Source Copy */
				changes=0;
				offset=number_decode(patch_data,&patch_ptr);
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

	/* write output */
	output_fd=open("out.out",O_WRONLY|O_CREAT,0666);
	write(output_fd,output,MAXSIZE);
	close(output_fd);

	return 0;
}
