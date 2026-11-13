#include "Porong/image.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

img_t mkimg(const size_t width, const size_t height, const size_t depth){
	img_t img= {
		.width= width,
		.height= height,
		.depth= depth,
		.pixels= malloc(4*width*height)};
	if(!img.pixels){
		img.width= 0;
		img.height= 0;
		img.depth= 0;
	}else{
		memset(img.pixels, 0, 4*width*height);
	}
	return img;
}

int chimg(img_t*img, const size_t y, const size_t x, uint32_t color){
	if(!img || !img->pixels) return 1;
	if(y >= (img->height) || x >= (img->width)) return 5;
	img->pixels[y*(img->width)+x]= color;
	return 0;
}
int reszimg(img_t*img, const size_t width, const size_t height){
	if(!img || !img->pixels) return 1;
	if(width==0 || height==0) return 5;
	img_t tmpimg= mkimg(width, height, (img->depth));
	if(!tmpimg.pixels) return 11;
	rmimg(&tmpimg);
	return 0;
}
int img2mat(img_t*img, mat_t*mat){
	if(!img || !img->pixels) return 1;
	if(!mat || !mat->elements) return 2;
	mat_t tmpmat= mkmat(img->width, img->height);
	if(!tmpmat.elements) return 11;
	for(size_t i=0; i<(img->width)*(img->height); i++){
		for(size_t j=0; j<(img->width)*(img->height); j++){
			size_t x1= i%(img->width), y1= i/(img->width);
			size_t x2= j%(img->width), y2= j/(img->width);
		}
	}
	rmmat(&tmpmat);
	return 0;
}

int exportimg(const char*const fpath, img_t*img){
	if(!fpath) return 1;
	if(!img || !img->pixels) return 2;
	FILE*fptr= fopen(fpath, "w");
	if(!fptr) return 11;
	fprintf(fptr, "P6\n%zu %zu\n%zu\n", img->width, img->height, img->depth);
	for(size_t i=0; i<(img->width)*(img->height); i++){
		int r= ((img->pixels[i])&(0x00ff0000))>>16;
		int g= ((img->pixels[i])&(0x0000ff00))>>8;
		int b= ((img->pixels[i])&(0x000000ff));
		fprintf(fptr, "%c%c%c", r, g, b);
	}
	fclose(fptr);
	return 0;
}
void rmimg(img_t*img){
	if(!img) return;
	if(img->pixels){
		free(img->pixels);
		(img->pixels)= NULL;}
	return;
}
