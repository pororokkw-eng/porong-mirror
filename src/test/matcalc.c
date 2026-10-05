#include <stdio.h>

#include "Porong/matrix/matrix.h"

int main(void){
	TypeMat A= Mat(3,3);

	SetElementMat(&A, 0,0, 4);
	SetElementMat(&A, 0,1, 1);
	SetElementMat(&A, 0,2, 6);

	SetElementMat(&A, 1,0, 7);
	SetElementMat(&A, 1,1, 2);
	SetElementMat(&A, 1,2, 5);

	SetElementMat(&A, 2,0, 3);
	SetElementMat(&A, 2,1, 9);
	SetElementMat(&A, 2,2, 7);

	PrintMat(&A);

	DetMat(&A);
	PrintMat(&A);

	FreeMat(&A);

	return 0;
}
