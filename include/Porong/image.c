#include "Porong/image.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include <float.h>

static void skip_ppm_comment(FILE*fptr);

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
img_t ldimg(const char*const fpath){
	size_t width, height, depth;
	int ch;
	char line[1024];
	FILE*fptr= fopen(fpath, "rb");
	if(!fptr) return mkimg(0,0,0);
	char magic[3]= {0};
	if(fscanf(fptr, "%2s", magic)!=1 || strcmp(magic, "P6")){
		fclose(fptr); return mkimg(0,0,0);}
	skip_ppm_comment(fptr);
	fscanf(fptr, "%zu", &width);
	skip_ppm_comment(fptr);
	fscanf(fptr, "%zu", &height);
	skip_ppm_comment(fptr);
	fscanf(fptr, "%zu", &depth);
	fgetc(fptr);
	img_t img= mkimg(width, height, depth);
	uint8_t*buf= malloc(width*height*3);
	if(!buf){
		fclose(fptr);
		return mkimg(0,0,0);}
	if(fread(buf, 1, width*height*3, fptr)!=width*height*3){
		free(buf); fclose(fptr);
		return mkimg(0,0,0);}
	fclose(fptr);
	for(size_t i=0; i<(width*height); i++){
		uint32_t r= buf[i*3+0];
		uint32_t g= buf[i*3+1];
		uint32_t b= buf[i*3+2];
		img.pixels[i]= (0xFFu<<24)|(r<<16)|(g<<8)|b;
	}
	free(buf);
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
	mat_t tmpmat= mkmat(img->width*3, img->height);
	if(!tmpmat.elements) return 11;
	for(size_t i=0; i<(img->width)*(img->height); i++){
		tmpmat.elements[i*3+0]= ((img->pixels[i]&(0x00ff0000))>>16)/(float)(img->depth);
		tmpmat.elements[i*3+1]= ((img->pixels[i]&(0x0000ff00))>>8)/(float)(img->depth);
		tmpmat.elements[i*3+2]= (img->pixels[i]&(0x000000ff))/(float)(img->depth);
	}
	float*tmp= realloc(mat->elements, sizeof(float)*3*(img->width)*(img->height));
	if(!tmp){rmmat(&tmpmat); return 11;}
	(mat->elements)= tmp;
	(mat->rows)= (tmpmat.rows);
	(mat->cols)= (tmpmat.cols);
	memcpy(mat->elements, tmpmat.elements, sizeof(float)*3*(img->width)*(img->height));
	rmmat(&tmpmat);
	return 0;
}
int mat2img(img_t*img, mat_t*mat){
	if(!img || !img->pixels) return 1;
	if(!mat || !mat->elements) return 2;
	if((mat->rows/3)==0 || (mat->cols)==0) return 5;
	uint32_t*tmppix= realloc(img->pixels, 4*(mat->rows/3)*(mat->cols));
	if(!tmppix) return 11;
	(img->pixels)= tmppix;
	(img->width)= (mat->rows/3);
	(img->height)= (mat->cols);
	(img->depth)= 255;
	for(size_t i=0; i<(img->width)*(img->height); i++){
		img->pixels[i]=  ((uint32_t)mat->elements[3*i+0]<<16)*(img->depth);
		img->pixels[i]+= ((uint32_t)mat->elements[3*i+1]<<8)*(img->depth);
		img->pixels[i]+= ((uint32_t)mat->elements[3*i+2])*(img->depth);
	}
	return 0;
}

int exportimg(const char*const fpath, img_t*img){
	if(!fpath) return 1;
	if(!img || !img->pixels) return 2;
	FILE*fptr= fopen(fpath, "wb");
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

static void skip_ppm_comment(FILE*fptr){
	if(!fptr) return;
	int ch;
	char line[1024];
	while((ch= fgetc(fptr))!=EOF){
		if(isspace(ch)) continue;
		if(ch=='#')
			fgets(line, sizeof(line), fptr);
		else{
			ungetc(ch, fptr); break;}
	}
}
