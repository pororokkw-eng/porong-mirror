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
int MulMat(TypeMat*A, TypeMat*B){
	if(!A || !A->elements) return 1;
	if(!B || !B->elements) return 2;
	if(A->cols != B->rows) return 5;

	TypeMat T= Mat(A->rows, B->cols);
	if(!T.elements) return 11;

	for(size_t i=0;i<(T.rows)*(T.cols);i++){
		T.elements[i]= 0.0;
		for(size_t j=0;j<(A->cols);j++){
			size_t rowA= (i)/(T.cols);
			size_t colB= (i)%(T.rows);
			double elemA= *(A->elements +rowA*(A->cols) +j);
			double elemB= *(B->elements +j*(B->cols) +colB);
			T.elements[i]+= elemA*elemB;
		}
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
	printf("\nE[%zu, %zu]\n", row1, row2);
	for(size_t col=0;col<(A->cols);col++){
		double*r1= A->elements +row1*(A->cols);
		double*r2= A->elements +row2*(A->cols);
		__SWAP_DBL(r1+col, r2+col);
	}
	PrintMat(A);
	return 0;
}
int ScaleMatRow(TypeMat*A, 
		size_t row, double k){
	if(!A || !A->elements) return 1;
	if(row >= A->rows) return 5;
	printf("\nE[%zu](%lf)\n", row, k);
	for(size_t col=0;col<(A->cols);col++)
		*(A->elements +row*(A->cols) +col)*= k;
	PrintMat(A);
	return 0;
}
int ScaleAddMatRow(TypeMat*A,
		size_t rowd, size_t rows, double k){
	if(!A || !A->elements) return 1;
	if(rowd >= A->rows || rows >= A->rows) return 5;
	if(rowd == rows) return 5;
	printf("\nE[%zu, %zu](%lf)\n", rowd, rows, k);
	for(size_t col=0;col<(A->cols);col++){
		*(A->elements +rowd*(A->cols) +col)+= 
			k**(A->elements +rows*(A->cols) +col);
	}
	PrintMat(A);
	return 0;
}
double DetMat(TypeMat*A){
	if(!A || !A->elements) return NAN;
	if(A->rows != A->cols) return NAN;
	size_t count=0;
	double det= 1.0;
	size_t cols= A->cols, rows= A->rows;
	size_t pivot_idx= 0;
	size_t pivot_row= 0;
	size_t current_row= 0;
	double C= *(A->elements +cols);
	double K=1.0;
	while(1){
		count++;
		printf("\nCOUNT: %zu\n", count);
		bool flag= 0;
		if(pivot_idx+1 >= rows*cols) break;
		pivot_row= pivot_idx/cols;
		if(current_row >= rows){
			pivot_idx= pivot_idx+cols+1;
			current_row= pivot_row;
			C= *(A->elements +(pivot_row+1)*(cols) +pivot_row);
			flag= 1;
			//printf("(IN) C == %lf\n", C);
		}
		double current_element= *(A->elements +current_row*(cols) +pivot_row);
		double k= C/current_element;
		ScaleMatRow(A, current_row, -k);
		ScaleAddMatRow(A, current_row, pivot_row, 1.0); current_row++;
		//printf("(OUT) C == %lf\n", C);
		//printf("(OUT) current_element == %lf\n", current_element);
		//printf("(OUT) k == %lf\n", k);
		K*= k;
		if(!flag) current_row++;
	}
	pivot_idx= 0;
	for(size_t count=0;count<rows;count++){
		double pivot_element= *(A->elements +pivot_idx);
		double k= 1.0/pivot_element;
		ScaleMatRow(A, count, k);
	}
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
