/* try my own patching */


// 1659 = orig
// 1427 = using some ideas from dps to compact integers
// 1391 = merge nearby patches together
// 1482-28 = sorting seems to pessimize because offsets much larger
// 1295 = find elsewhere (left)
// 1255 = also find elsewhere (right)

// TODO:
//	search for pattern elsewhere in memory
//	update where searching from so can find it if we wrote it
//	sort by size and do all same-sized patches at once

#define VERSION "0.1"

#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <errno.h>

//static int debug=0;

static int maxsize=0;
static unsigned char *input;
static unsigned char *desired;
static unsigned char *current;
static unsigned char *patch_data;

static int patch_ptr;

#define PATCH_METHOD_INLINE	0
#define PATCH_METHOD_ELSEWHERE	1
#define PATCH_DONE		3

struct patch_data_line {
	int type;
	int start_address;
	int copy_src;
	int length;
};

static int num_patches=0;
static struct patch_data_line patch_vault[8192];




void print_stats(int differences, int diff_bytes, int max_run) {

//	fprintf(stderr,"Total differences: %d, %d bytes, max_run %d\n",
//		differences,diff_bytes,max_run);

	printf("; Total differences: %d, %d bytes, max_run %d\n",
		differences,diff_bytes,max_run);

}

static int number_encode(uint64_t data, unsigned char *buffer, int *ptr) {

	int total=0;
	uint8_t x;

	while(1) {
		x = data & 0x7f;
		data >>= 7;
		if (data==0) {
			buffer[*ptr]=(0x80 | x);
			(*ptr)++;
			total++;
			break;
                }
		buffer[*ptr]=(x);
		(*ptr)++;
		total++;
                data--;
        }

        return total;
}



static int gather_patches(unsigned char *image1,unsigned char *image2) {

	int i;
	int diff_start=0,in_diff=0,run_length=0;

	for(i=0;i<maxsize;i++) {
		/* see if don't match */
		if (image1[i]!=image2[i]) {

			/* not in a patch, so start one */
			if (in_diff==0) {
				diff_start=i;
				in_diff=1;
//				diff_diff=i-last_diff;	// gap since last diff
//				last_diff=i;		// store this to calc above
			}
			else {

			}
		}

		/* ended a diff */
		else if (in_diff) {
			run_length=i-diff_start;

			patch_vault[num_patches].type=PATCH_METHOD_INLINE;
			patch_vault[num_patches].length=run_length;
			patch_vault[num_patches].start_address=diff_start;

//			last_diff=i;
			in_diff=0;
			num_patches++;
		}
	}

	printf("Generated %d patches\n",num_patches);

	return 0;
}

#if 0
static int patch_compare(const void *p1, const void *p2) {

	return (((struct patch_data_line *)(p1))->length)-
		(((struct patch_data_line *)(p2))->length);

}

/*============================ */
/* sort by length              */
static void optimize_sort_by_length(unsigned char *image1,unsigned char *image2) {

	printf("OPTIMIZE: sort the patches by size\n");

	qsort(patch_vault,num_patches,sizeof(struct patch_data_line),patch_compare);

}
#endif


static int max(int a, int b) {
	return (a > b) ? a : b;
}

static int min(int a, int b) {
	return (a < b) ? a : b;
}


/* image1=current */
/* image2=desired (patch value) */
static int find_elsewhere_left(unsigned char *image1,unsigned char *image2,
			int maxsize,int patch_start,int patchlen) {

	int k;

	/* don't match if too small */
	if (patchlen<4) return -1;

	for(k=0;k<maxsize-patchlen;k++) {
		/* don't match if ourselves */
		int maxl,minr;
		maxl=max(k,patch_start);
		minr=min(k+patchlen,patch_start+patchlen);

		if (maxl<minr) continue;

//		if ((k>=patch_start) && (k<patch_start+patchlen)) continue;

		if (!memcmp(image1+k,image2+patch_start,patchlen)) {
			int l;
//			printf("Is %x>=%x and <%x ",k,patch_start,patch_start+patchlen);
			printf("Match Left: src (%x)=",k);
			for(l=0;l<patchlen;l++) printf("%02X ",*(image1+k+l));
			printf("Match: dest (%x)=",patch_start);
			for(l=0;l<patchlen;l++) printf("%02X ",*(image2+patch_start+l));
			printf("\n");

			return k;
		}
	}
	return -1;
}


static int find_elsewhere_right(unsigned char *image1,unsigned char *image2,
			int maxsize,int patch_start,int patchlen,int sublen) {

	/* patchlen = length of overall patch */
	/* sublen = how many right-most to check */

	int k,offset;

	offset=patchlen-sublen;

	/* don't match if too small */
	if (patchlen<4) return -1;

	for(k=0;k<maxsize-patchlen;k++) {
		/* don't match if ourselves */
		int maxl,minr;
		maxl=max(k,patch_start+offset);
		minr=min(k+patchlen,patch_start+offset+patchlen);

		if (maxl<minr) continue;

		/* don't match if ourselves */
//		if ((k>=patch_start+offset) && (k<patch_start+patchlen)) continue;

		if (!memcmp(image1+k,image2+patch_start+offset,sublen)) {
			int l;
			printf("Match Right: src (0x%x)=",k);
			for(l=0;l<sublen;l++) printf("%02X ",
				*(image1+k+l));
			printf("Match: dest (%x)=",patch_start);
			for(l=offset;l<patchlen;l++) printf("%02X ",
				*(image2+patch_start+l));
			printf("\n");

			return k;
		}
	}
	return -1;
}


/*============================ */
/* search for it elsewhere     */

/* image1 = original memory state */
/* image2 = desired memory state */
/* image3 = current memory state */

/* we can search image3, before and after our current patch */
/* advanced LZ77 etc somehow can copy out the values at being written */
/*	not sure how you get that to work */

static void optimize_find_elsewhere(unsigned char *image1,
					unsigned char *image2,
					unsigned char *image3) {

	int i,k,length,start,result;

	printf("OPTIMIZE: look for existing values to copy\n");

	for(i=0;i<num_patches;i++) {

		length=patch_vault[i].length;
		start=patch_vault[i].start_address;

		for(k=length;k>3;k--) {
//		k=length; {
			/* try left first */
			result=find_elsewhere_left(image3,image2,maxsize,start,k);
			if (result>=0) {
				printf("\tFound match of %d for 0x%x len %d at 0x%x!!!\n",
						k,start,length,result);


				/* insert room to hold split if needed */
				if (k!=length) {
					/* move everything up 1 */
					memmove(&patch_vault[i+1],	/* dest */
						&patch_vault[i],	/* src */
						sizeof(struct patch_data_line)*
							(num_patches-i));
					/* setup split part */
					patch_vault[i+1].type=PATCH_METHOD_INLINE;
					patch_vault[i+1].length=length-k;
					patch_vault[i+1].start_address=start+k;
					printf("Created new line: len=%d addr=%d\n",
						patch_vault[i+1].length,
						patch_vault[i+1].start_address);

					num_patches++;


				}
				patch_vault[i].type=PATCH_METHOD_ELSEWHERE;
				patch_vault[i].copy_src=result;
				patch_vault[i].length=k;

				break;
			}

			/* try right next */
			result=find_elsewhere_right(image3,image2,
				maxsize,start,length,k);
			if (result>=0) {
				printf("\tFound match of %d for 0x%x len %d at 0x%x!!!\n",
						k,start,length,result);

				/* insert room to hold split if needed */
				if (k!=length) {
					/* move everything up 1 */
					memmove(&patch_vault[i+1],	/* dest */
						&patch_vault[i],	/* src */
						sizeof(struct patch_data_line)*
							(num_patches-i));
					/* setup split part */
					patch_vault[i].type=PATCH_METHOD_INLINE;
					patch_vault[i].length=length-k;
					patch_vault[i].start_address=start;

					patch_vault[i+1].type=PATCH_METHOD_ELSEWHERE;
					patch_vault[i+1].copy_src=result;
					patch_vault[i+1].length=k;
					patch_vault[i+1].start_address=start+(length-k);

					printf("Created new line: len=%d addr=%d\n",
						patch_vault[i].length,
						patch_vault[i].start_address);

					num_patches++;
				} else {
					patch_vault[i].type=PATCH_METHOD_ELSEWHERE;
					patch_vault[i].copy_src=result;
					patch_vault[i].length=k;
					patch_vault[i].start_address=start+(length-k);
				}
				break;
			}

		}
		/* apply patch to current regardless */
		for(k=0;k<length;k++) {
			image3[start+k]=image2[start+k];
		}
	}
}

/*============================ */
/* combine nearby patches      */
/*  if two less than 4 apart, save bytes by combining them */
/*      AA AA AA -- -- BB BB BB */
/*  length (usually 1) offset (usually 1) byte, which is why cutoff is 3 */

static void optimize_merge_nearby(unsigned char *image1,unsigned char *image2) {

	int i,length,start,length2,start2;
	int merges=0;

merge_try_again:
	merges=0;

	printf("OPTIMIZE: merging close together patches\n");

	i=0;
	while(i<num_patches-1) {

		length=patch_vault[i].length;
		start=patch_vault[i].start_address;

		length2=patch_vault[i+1].length;
		start2=patch_vault[i+1].start_address;


		if (start2-(start+length)<4) {
			merges++;
			printf("\tMerging %i: %x and %x\n",
				i,start,start2);

			patch_vault[i].length=length+
				(start2-(start+length))+
				length2;

			/* move everything up 1 */
			memmove(&patch_vault[i+1],
				&patch_vault[i+2],
				sizeof(struct patch_data_line)*
					(num_patches-(i+2)));

			num_patches--;
		} else {
			i++;
		}
	}
	printf("\t%d successful merges\n",merges);

	if (merges>0) goto merge_try_again;
}



//============================

static int dump_patches(unsigned char *image1,unsigned char *image2) {

	int i,j;
	int diff_bytes=0;
	int start_addr=0,diff_diff=0,run_length=0;
	int max_run=0,differences=0,prev_addr=0,prev_len=0;
	int command,offset=0;

	printf("Dumping patches to memory\n");

for(i=0;i<num_patches;i++) {

	/* common */
	run_length=patch_vault[i].length;
	start_addr=patch_vault[i].start_address;
	diff_diff=(start_addr-prev_addr)-prev_len;

	differences+=run_length;

	switch(patch_vault[i].type) {

	case PATCH_METHOD_INLINE:

		command=((run_length-1)<<2)|PATCH_METHOD_INLINE;

		diff_bytes+=number_encode(command,patch_data,&patch_ptr);

		offset=diff_diff;
		diff_bytes+=number_encode(offset,patch_data,&patch_ptr);

		printf("length=%d outaddr=0x%X diff=%d ",run_length,start_addr,diff_diff);

		for(j=0;j<run_length;j++) {
			printf(" $%02X",image2[start_addr+j]);
			patch_data[patch_ptr]=image2[start_addr+j];
			patch_ptr++;
			diff_bytes++;
		}

		printf("\n");
		prev_addr=start_addr;
		prev_len=run_length;

		break;

	case PATCH_METHOD_ELSEWHERE:

		command=((run_length-1)<<2)|PATCH_METHOD_ELSEWHERE;

		diff_bytes+=number_encode(command,patch_data,&patch_ptr);

		offset=diff_diff;
		diff_bytes+=number_encode(offset,patch_data,&patch_ptr);

		printf("length=%d outaddr=0x%X diff=%d srcaddr=0x%X",
			run_length,start_addr,diff_diff,
			patch_vault[i].copy_src);

			for(j=0;j<run_length;j++) {
				printf(" $%02x",input[patch_vault[i].copy_src+j]);
			}

		diff_bytes+=number_encode(patch_vault[i].copy_src,
			patch_data,&patch_ptr);

		printf("\n");
		prev_addr=start_addr;
		prev_len=run_length;

		break;

	default:
		printf("Unknown patch type!\n");
		break;

	}
}
	printf("Placing DONE marker\n");
	command=PATCH_DONE;
	diff_bytes+=number_encode(command,patch_data,&patch_ptr);

	print_stats(differences,diff_bytes,max_run);

	return diff_bytes;
}

#if 0
static int find_biggest_patch(unsigned char *input,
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

#endif

static void print_help(char *name,int version) {

	printf("\nbps_patch version %s\n",VERSION);

	if (version) exit(1);

	printf("\nUsage: %s input desired generated_patch\n\n",name);
	printf("\n");

	exit(1);
}


int main(int argc, char **argv) {

	int input_fd,output_fd,desired_fd;
	//int input_pointer=0,desired_pointer=0;
	//int differences=0;
	int c;
	struct stat stat_data;
	//int first_difference=-1,last_difference=0;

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

	current=calloc(sizeof(char),maxsize);
	if (current==NULL) {
		fprintf(stderr,"Error allocating current\n");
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

	/* read current */
	input_fd=open(argv[optind],O_RDONLY);
	if (input_fd<0) {
		fprintf(stderr,"Error reading %s: %s\n",
			argv[optind],strerror(errno));
		exit(-1);
	}
	read(input_fd,current,maxsize);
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

	/***********************************/
	/* gather diffs into patch_vaule   */
	/***********************************/

	gather_patches(input,desired);

	/************************/
	/* optimize             */
	/************************/

	optimize_merge_nearby(input,desired);
	optimize_find_elsewhere(input,desired,current);
//	optimize_sort_by_length(input,desired);

	/************************/
	/* dump vault to binary */
	/************************/

	dump_patches(input,desired);

	/************************/
	/* write output to disk */
	/************************/

	output_fd=open(argv[optind+2],O_WRONLY|O_CREAT|O_TRUNC,0666);
	if (output_fd<0) {
		fprintf(stderr,"Error writing file %s: %s\n",
			argv[optind+2],strerror(errno));
		exit(-1);
	}
	write(output_fd,patch_data,patch_ptr);
	close(output_fd);

	return 0;
}
