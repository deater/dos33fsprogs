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

static int maxsize=0;
static unsigned char *input;
static unsigned char *desired;
static unsigned char *patch_data;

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
