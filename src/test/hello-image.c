#include "Porong/image.h"

#include <stdio.h>

int main(int argc, char**argv){
	if(argc!=4) return 1;
	img_t img= ldimg(argv[1]);
	mat_t A= mkmat(2,4);
	mat_t C= mkmat(2,2);
	exportimg(argv[2], &img);
	img2mat(&img, &A);
	//mulmat(&A, 0, &A, 1, &C);
	mat2img(&img, &C);
	exportimg(argv[3], &img);
	//exportimg(argv[3], &img);
	rmimg(&img);
	rmmat(&A);
	rmmat(&C);
	return 0;
}
