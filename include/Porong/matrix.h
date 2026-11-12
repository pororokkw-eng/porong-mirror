#ifndef PORONG_MATRIX_H
#define PORONG_MATRIX_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct PORONG_TYPE_MATRIX mat_t;

struct PORONG_TYPE_MATRIX{
	size_t rows, cols;
	float*elements;
};

mat_t mkmat(const size_t rows, const size_t cols);

int setmat(mat_t*A, const size_t row, const size_t col, const float value);
int addmat(mat_t*A, mat_t*B, mat_t*C);
int submat(mat_t*A, mat_t*B, mat_t*C);
int scalemat(mat_t*A, const float c, mat_t*C);
int mulmat_cpu(mat_t*A, mat_t*B, mat_t*C);
int mulmat(mat_t*A, bool tA, mat_t*B, bool tB, mat_t*C);

int geluforward(mat_t*A);

mat_t randmat(const size_t rows, const size_t cols);

int printmat(mat_t*A);

void rmmat(mat_t*A);

#ifdef __cplusplus
}
#endif

#endif
