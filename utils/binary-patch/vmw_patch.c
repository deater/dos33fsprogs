/* Implements VMW diff patching */

#define VERSION "0.1"

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <errno.h>

#define PATCH_METHOD_INLINE	0
#define PATCH_METHOD_ELSEWHERE	1
#define PATCH_DONE		3

static int maxsize=0;
static unsigned char *patch_data;
static unsigned char *input;
static unsigned char *output;

static int patch_ptr=0;

static int number_decode(unsigned char *buffer, int *ptr) {
	int data = 0, shift = 1, x;

	while(1) {
		printf("buffer[%x]=%x\n",*ptr,buffer[*ptr]);
		x = buffer[*ptr]; (*ptr)++;
		data += (x & 0x7f) * shift;
		if (x & 0x80) break;
		shift <<= 7;
		data += shift;
	}
	return data;
}

static void print_help(char *name,int version) {

	printf("\nbps_patch version %s\n",VERSION);

	if (version) exit(1);

	printf("\nUsage: %s original patch outputfile\n\n",name);
	printf("\n");

	exit(1);
}


int main(int argc, char **argv) {

	int patch_fd,input_fd,output_fd;
	int patch_size;
	int action,command,length,offset,copy_src;
	int output_pointer=0;
	int c,patch_done=0;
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

	output=calloc(sizeof(char),maxsize);
	if (output==NULL) {
		fprintf(stderr,"Error allocating output\n");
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

	/* read output */
	input_fd=open(argv[optind],O_RDONLY);
	if (input_fd<0) {
		fprintf(stderr,"Error reading %s: %s\n",
			argv[optind],strerror(errno));
		exit(-1);
	}
	read(input_fd,output,maxsize);
	close(input_fd);


	/* read in patch */
	printf("Reading in patch from %s\n",argv[optind+1]);
	patch_fd=open(argv[optind+1],O_RDONLY);
	if (patch_fd<0) {
		fprintf(stderr,"Error opening %s: %s\n",
			argv[optind+1],strerror(errno));
		exit(-1);
	}

	patch_size=read(patch_fd,patch_data,maxsize);
	if (patch_size<0) {
		fprintf(stderr,"Error reading\n");
		exit(-1);
	}
	close(patch_fd);

	while(!patch_done) {
		printf("0x%x: ",patch_ptr);
		action=number_decode(patch_data,&patch_ptr);
		command=action&3;
		length=(action>>2)+1;

		printf("action: %x command=%d length=%d\n",
			action,command,length);

		switch(command) {
			case PATCH_METHOD_INLINE:	/* Inline (0) */
				printf("Inline length=%d\n",length);
				offset=number_decode(patch_data,&patch_ptr);
				printf("New addr=%x+%x=%x\n",
					output_pointer,offset,output_pointer+offset);
				output_pointer+=offset;
				while(length) {
					printf("\toutput[0x%x]=patch[0x%x] (%x)\n",
						output_pointer,patch_ptr,patch_data[patch_ptr]);
					output[output_pointer]=patch_data[patch_ptr];
					output_pointer++;
					patch_ptr++;
					length--;
				}
				break;
			case PATCH_METHOD_ELSEWHERE:	/* elsewhere (1) */
				printf("Copy length=%d\n",length);
				offset=number_decode(patch_data,&patch_ptr);
				printf("New addr=%x+%x=%x\n",
					output_pointer,offset,output_pointer+offset);
				output_pointer+=offset;
				copy_src=number_decode(patch_data,&patch_ptr);
				printf("Copy src=0x%x\n",copy_src);

				while(length) {
					printf("\toutput[0x%x]=mem[0x%x] (%x)\n",
						output_pointer,
						copy_src,input[copy_src]);
					output[output_pointer]=output[copy_src];
					output_pointer++;
					copy_src++;
					length--;
				}
				break;
			case 3: /* PATCH_DONE */
				printf("Patch done!\n");
				patch_done=1;
				break;
			case 2:
			default:
				printf("Unknown command!\n");
				break;
		}
	}

	/* write output */
	output_fd=open(argv[optind+2],O_WRONLY|O_CREAT|O_TRUNC,0666);
	if (output_fd<0) {
		fprintf(stderr,"Error writing file %s: %s\n",
			argv[optind+2],strerror(errno));
		exit(-1);
	}
	write(output_fd,output,maxsize);
	close(output_fd);

	return 0;
}
