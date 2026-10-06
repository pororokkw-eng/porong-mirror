#include "Porong/matrix/matrix.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <float.h>
#include <stdbool.h>

/* Internal: Swap */
int __SWAP_DBL(double*a, double*b);

TypeMat Mat(size_t rows, size_t cols){
	TypeMat A={
		.rows= rows,
		.cols= cols,
		.elements= malloc(sizeof(double)*rows*cols)};
	if(A.elements){
		for(size_t i=0;i<rows*cols;i++)
			*(A.elements+i)= 0.0;
	}
	return A;
}

int SetElementMat(TypeMat*A, size_t row, size_t col, double value){
	if(!A || !A->elements) return 1;
	if(row >= A->rows || col >= A->cols) return 5;
	*(A->elements +row*(A->cols) +col)= value;
	return 0;
}

int PrintMat(TypeMat*A){
	if(!A || !A->elements) return 1;
	printf("(mat) [\n");
	for(size_t i=0;i<(A->rows)*(A->cols);i++){
		if((i+1)%(A->cols)==1)
			printf("\t[");
		printf("%10lf", *(A->elements +i));
		if((i+1)%(A->cols)==0)
			printf("]\n");
		else
			printf(", ");
	}
	printf("] (%zu x %zu)\n", A->rows, A->cols);
	return 0;
}

int AddMat(TypeMat*A, TypeMat*B){
	if(!A || !A->elements) return 1;
	if(!B || !B->elements) return 2;
	if(A->rows != B->rows || A->cols != B->cols) return 5;
	for(size_t i=0;i<(A->rows)*(A->cols);i++)
		*(A->elements +i)+= *(B->elements +i);
	return 0;
}
int SubMat(TypeMat*A, TypeMat*B){
	if(!A || !A->elements) return 1;
	if(!B || !B->elements) return 2;
	if(A->rows != B->rows || A->cols != B->cols) return 5;
	for(size_t i=0;i<(A->rows)*(A->cols);i++)
		*(A->elements +i)-= *(B->elements +i);
	return 0;
}
int ScaleMat(double k, TypeMat*A){
	if(!A || !A->elements) return 1;
	for(size_t i=0;i<(A->rows)*(A->cols);i++)
		*(A->elements +i)*= k;
	return 0;
}
int MulMat(TypeMat*C, TypeMat*A, TypeMat*B){
	if(!A || !A->elements) return 1;
	if(!B || !B->elements) return 2;
	if(!C || !C->elements) return 3;
	if(A->cols != B->rows) return 5;

	size_t rowC= A->rows, colC= B->cols;
	double*tmpC= realloc(C->elements, sizeof(double)*rowC*colC);
	if(!tmpC) return 11;
	C->elements= tmpC;

	for(size_t i=0;i<rowC*colC;i++){
		C->elements[i]= 0.0;
		for(size_t j=0;j<(A->cols);j++){
			size_t rowA= (i)/(colC);
			size_t colB= (i)%(rowC);
			double elemA= *(A->elements +rowA*(A->cols) +j);
			double elemB= *(B->elements +j*(B->cols) +colB);
			C->elements[i]+= elemA*elemB;
		}
	}

	return 0;
}
int TransMat(TypeMat*A){
	if(!A || !A->elements) return 1;
	TypeMat T= Mat(A->cols, A->rows);
	if(!T.elements) return 11;

	for(size_t row=0;row<(T.rows);row++){
		for(size_t col=0;col<(T.cols);col++)
			T.elements[row*(T.cols) +col]=
				*(A->elements +col*(A->cols) +row);
	}

	double*tmpA= realloc(A->elements, sizeof(double)*(T.rows)*(T.cols));
	if(!tmpA){
		FreeMat(&T); return 11;}
	A->elements= tmpA;
	A->rows= T.rows; A->cols= T.cols;
	memcpy(A->elements, T.elements, sizeof(double)*(T.rows)*(T.cols));

	FreeMat(&T);
	return 0;
}
int ExchangeMatRows(TypeMat*A,
		size_t row1, size_t row2){
	if(!A || !A->elements) return 1;
	if(row1 >= A->rows || row2 >= A->rows) return 5;
	//printf("\nE[%zu, %zu]\n", row1, row2);
	for(size_t col=0;col<(A->cols);col++){
		double*r1= A->elements +row1*(A->cols);
		double*r2= A->elements +row2*(A->cols);
		__SWAP_DBL(r1+col, r2+col);
	}
	//PrintMat(A);
	return 0;
}
int ScaleMatRow(TypeMat*A, 
		size_t row, double k){
	if(!A || !A->elements) return 1;
	if(row >= A->rows) return 5;
	//printf("\nE[%zu](%lf)\n", row, k);
	for(size_t col=0;col<(A->cols);col++)
		*(A->elements +row*(A->cols) +col)*= k;
	//PrintMat(A);
	return 0;
}
int ScaleAddMatRow(TypeMat*A,
		size_t rowd, size_t rows, double k){
	if(!A || !A->elements) return 1;
	if(rowd >= A->rows || rows >= A->rows) return 5;
	if(rowd == rows) return 5;
	//printf("\nE[%zu, %zu](%lf)\n", rowd, rows, k);
	for(size_t col=0;col<(A->cols);col++){
		*(A->elements +rowd*(A->cols) +col)+= 
			k**(A->elements +rows*(A->cols) +col);
	}
	//PrintMat(A);
	return 0;
}
double DetMat(TypeMat*A){
	if(!A || !A->elements) return NAN;
	if(A->rows != A->cols) return NAN;
	double det= 1.0;
	size_t pivot_idx= 0;
	size_t rows= A->rows, cols= A->cols;
	size_t current_row= 0;
	for(size_t count=0;count<(rows*cols-rows)/2;count++){
		size_t pivot_row= pivot_idx/cols;
		if(pivot_row+current_row+1 >= rows){
			current_row= 1;
			pivot_idx+= cols; pivot_idx++;
			pivot_row= pivot_idx/cols;}
		else current_row++;
		double P= *(A->elements +pivot_idx);
		double C= *(A->elements +pivot_idx +current_row*cols);
		double k= C/P;
		ScaleMatRow(A, pivot_row, -k);	det/=(-k);
		ScaleAddMatRow(A, pivot_row +current_row, pivot_row, 1.0);
	}
	pivot_idx= 0;
	for(size_t count=0;count<rows;count++){
		double P= *(A->elements +pivot_idx);
		ScaleMatRow(A, count, 1.0/P);	det/=(1.0/P);
		pivot_idx= pivot_idx +cols+1;
	}
	pivot_idx= rows*cols-1;
	current_row= 0;
	for(size_t count=0;count<(rows*cols-rows)/2;count++){
		size_t pivot_row= pivot_idx/cols;
		if(pivot_row-current_row <= 0){
			current_row= 1;
			pivot_idx-= cols; pivot_idx--;
			pivot_row= pivot_idx/cols;}
		else current_row++;
		double k= *(A->elements +pivot_idx -current_row*cols);
		ScaleAddMatRow(A, pivot_row -current_row, pivot_row, -k);
	}
	if(isnan(det)) return 0.0;
	return det;
}

void FreeMat(TypeMat*A){
	if(!A) return;
	if(A->elements){
		free(A->elements);
		A->elements= NULL;}
	return;
}

int __SWAP_DBL(double*a, double*b){
	if(!a || !b) return 1;
	double t= *a;
	*a= *b;
	*b= t;
	return 0;
}
