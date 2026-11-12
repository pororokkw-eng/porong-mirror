#ifndef PORONG_MATRIX_H
#include "Porong/matrix.h"
#endif

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

mat_t mkmat(const size_t rows, const size_t cols){
	mat_t mat= {
		.rows= rows,
		.cols= cols,
		.elements= malloc(sizeof(float)*rows*cols)};
	if(!mat.elements){
		mat.rows= mat.cols= 0;
	}else{
		for(size_t i=0; i<(rows*cols); i++)
			mat.elements[i]= 0.0f;
	}
	return mat;
}

int setmat(mat_t*A, const size_t row, const size_t col, const float value){
	if(!A || !A->elements) return 1;
	if(row>=(A->rows) || col>=(A->cols)) return 5;
	*(A->elements +row*(A->cols) +col)= value;
	return 0;
}
int addmat(mat_t*A, mat_t*B, mat_t*C){
	if(!A || !A->elements) return 1;
	if(!B || !B->elements) return 2;
	if(!C || !C->elements) return 3;
	if(A->rows != B->rows || A->cols != B->cols) return 5;
	if(A->rows != C->rows || A->cols != C->cols){
		float*tmp= realloc(C->elements,
				sizeof(float)*(A->rows)*(A->cols));
		if(!tmp) return 11;
		(C->elements)= tmp;
		(C->rows)= (A->rows);
		(C->cols)= (A->cols);
	}
	for(size_t i=0; i<(A->rows)*(A->cols); i++)
		C->elements[i]= A->elements[i] + B->elements[i];
	return 0;
}
int submat(mat_t*A, mat_t*B, mat_t*C){
	if(!A || !A->elements) return 1;
	if(!B || !B->elements) return 2;
	if(!C || !C->elements) return 3;
	if(A->rows != B->rows || A->cols != B->cols) return 5;
	if(A->rows != C->rows || A->cols != C->cols){
		float*tmp= realloc(C->elements,
				sizeof(float)*(A->rows)*(A->cols));
		if(!tmp) return 11;
		(C->elements)= tmp;
		(C->rows)= (A->rows);
		(C->cols)= (A->cols);
	}
	for(size_t i=0; i<(A->rows)*(A->cols); i++)
		C->elements[i]= A->elements[i] - B->elements[i];
	return 0;
}
int scalemat(mat_t*A, const float c, mat_t*C){
	if(!A || !A->elements) return 1;
	if(!C || !C->elements) return 3;
	if(C->rows != A->rows || C->cols != A->cols){
		float*tmp= realloc(C->elements,
				sizeof(float)*(A->rows)*(A->cols));
		if(!tmp) return 11;
		(C->elements)= tmp;
		(C->rows)= (A->rows);
		(C->cols)= (A->cols);
	}
	for(size_t i=0; i<(A->rows)*(A->cols); i++)
		C->elements[i]= A->elements[i] * c;
	return 0;
}
int mulmat_cpu(mat_t*A, mat_t*B, mat_t*C){
	if(!A || !A->elements) return 1;
	if(!B || !B->elements) return 2;
	if(!C || !C->elements) return 3;
	if(A->cols != B->rows) return 5;
	size_t rows= A->rows;
	size_t cols= B->cols;
	float*buf= malloc(sizeof(float)*rows*cols);
	if(!buf) return 11;
	for(size_t row= 0; row<rows; row++){
		for(size_t col=0; col<cols; col++){
			float sum= 0.0f;
			for(size_t k=0; k<(A->cols); k++)
				sum+= A->elements[row*(A->cols)+k] * B->elements[k*(B->cols)+col];
			buf[row*cols+col]= sum;
		}
	}
	float*tmp= realloc(C->elements, sizeof(float)*rows*cols);
	if(!tmp){free(buf); return 12;}
	(C->elements)= tmp;
	memcpy(C->elements, buf, sizeof(float)*rows*cols);
	(C->rows)= rows;
	(C->cols)= cols;
	free(buf);
	return 0;
}

mat_t randmat(const size_t rows, const size_t cols){
	mat_t mat= {
		.rows= rows,
		.cols= cols,
		.elements= malloc(sizeof(float)*rows*cols)};
	if(!mat.elements){
		mat.rows= mat.cols= 0;
	}else{
		for(size_t i=0; i<(rows*cols); i++)
			mat.elements[i]= (float)rand()/RAND_MAX;
	}
	return mat;
}

int printmat(mat_t*A){
	if(!A || !A->elements) return 1;
	for(size_t i=0; i<(A->rows); i++){
		for(size_t j=0; j<(A->cols); j++)
			printf("%lf\t", A->elements[i*(A->cols)+j]);
		printf("\n");
	}
	return 0;
}

void rmmat(mat_t*A){
	if(!A) return;
	if(A->elements){
		free(A->elements);
		(A->elements)= NULL;}
	return;
}
