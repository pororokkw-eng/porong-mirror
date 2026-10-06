#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "Porong/matrix/matrix.h"

int main(void){
	srand(time(NULL));

	TypeMat A= Mat(2,3);
	TypeMat B= Mat(3,4);
	TypeMat C= Mat(2,4);

	for(int i=0;i<2*3;i++)
		SetElementMat(&A, i/3,i%3, rand()%6);
	for(int i=0;i<3*4;i++)
		SetElementMat(&B, i/4,i%4, rand()%12);

	PrintMat(&A);
	PrintMat(&B);

	MulMat(&C, &A,&B);
	PrintMat(&C);

	FreeMat(&A);
	FreeMat(&B);
	FreeMat(&C);

	TypeMat M1= Mat(10,1000);
	TypeMat M2= Mat(1000,1000);
	TypeMat M3= Mat(10,1000);

	for(int i=0;i<10*1000;i++)
		SetElementMat(&M1, i/10,i%1000, (double)rand()/RAND_MAX);
	for(int i=0;i<1000*1000;i++)
		SetElementMat(&M2, i/1000,i%1000, (double)rand()/RAND_MAX);

	MulMat(&M3, &M1,&M2);
	PrintMat(&M3);

	FreeMat(&M1);
	FreeMat(&M2);
	FreeMat(&M3);

	return 0;
}
