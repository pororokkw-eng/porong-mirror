#ifndef PORONG_MATRIX_H
#define PORONG_MATRIX_H

#include <stddef.h>

typedef struct PORONG_TYPE_MATRIX TypeMat;

struct PORONG_TYPE_MATRIX{
	size_t rows, cols;
	double*elements;
};

TypeMat Mat(size_t rows, size_t cols);

int ResizeMat(TypeMat*A,
		size_t rows, size_t cols);
int SetElementMat(TypeMat*A,
		size_t row, size_t col, double value);

int PrintMat(TypeMat*A);

int AddMat(TypeMat*C, TypeMat*A, TypeMat*B);
int SubMat(TypeMat*C, TypeMat*A, TypeMat*B);
int ScaleMat(TypeMat*C, double k, TypeMat*A);
int MulMat(TypeMat*C, TypeMat*A, TypeMat*B);
int TransMat(TypeMat*C, TypeMat*A);
int ExchangeMatRows(TypeMat*A,
		size_t row1, size_t row2);
int ScaleMatRow(TypeMat*A, 
		size_t row, double k);
int ScaleAddMatRow(TypeMat*A,
		size_t rowd, size_t rows, double k);
double DetMat(TypeMat*A);

void FreeMat(TypeMat*A);

#endif
