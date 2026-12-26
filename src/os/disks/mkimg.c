#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stddef.h>

#include "os/disk/gpt.h"
#include "os/disk/msfat.h"
#include "os/crc32.h"

void print_help(const char* progname){
	fprintf(stderr, "%s - Make an GPT-formatted image for pOS.\n", progname);
	fprintf(stderr, "Usage:\n");
	fprintf(stderr, "\t%s [-Z SIZE] OUT_PATH\n", progname);
	fprintf(stderr, "\t%s -h\n", progname);
}

int main(int argc, char**argv){
	int	opt;
	char*	outpath= NULL;
	char	*unit;
	size_t	size= 67108864;		/* Default: 64 MiB == 67108864 Bytes. */

	while((opt= getopt(argc, argv, ":Z:h")) != -1){
		switch(opt){
			case 'Z':
				size= strtol(optarg, &unit, 10);
				if((strcmp(unit, "")) == 0) ;
				else if((strcmp(unit, "K")) == 0)
					size << 10;
				else if((strcmp(unit, "M")) == 0)
					size << 20;
				else if((strcmp(unit, "G")) == 0)
					size << 30;
				else{
					fprintf(stderr, "Error: unrecognized unit \"%s\".\n", unit);
					return 1;}
				break;
			case ':':
				fprintf(stderr, "Error: option `-%c' requires an argument.\n", optopt);
				return 1;
			case '?':
				fprintf(stderr, "Error: unrecognized option `-%c'.\n", optopt);
				return 1;
		}
	}

	printf("(main) optind == %d\n", optind);
	if(!argv[optind]){
		fprintf(stderr, "Error: output file path is not specified.\n");
		return 1;}
	outpath= strdup(argv[optind]);

	printf("(main) outpath == \"%s\"\n", outpath);
	printf("(main) size == %zu\n", size);

	free(outpath);
	return 0;
}
