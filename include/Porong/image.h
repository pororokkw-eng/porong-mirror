#ifndef PORONG_IMAGE_H
#define PORONG_IMAGE_H

#include <stddef.h>
#include <stdint.h>

#ifndef PORONG_MATRIX_H
#include "Porong/matrix.h"
#endif

typedef struct PORONG_TYPE_IMAGE img_t;

struct PORONG_TYPE_IMAGE{
	size_t width, height, depth;
	uint32_t*pixels;
};

img_t mkimg(const size_t width, const size_t height, const size_t depth);
img_t ldimg(const char*const fpath);

int chimg(img_t*img, const size_t y, const size_t x, uint32_t color);
int reszimg(img_t*img, const size_t width, const size_t height);
int img2mat(img_t*img, mat_t*mat);
int mat2img(img_t*img, mat_t*mat);

int exportimg(const char*const fpath, img_t*img);
void rmimg(img_t*img);

#endif
