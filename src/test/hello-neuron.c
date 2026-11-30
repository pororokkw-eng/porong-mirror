#ifndef PORONG_NEURAL_H
#include "Porong/neural.h"
#endif

#ifndef PORONG_MATRIX_H
#include "Porong/matrix.h"
#endif

#include <stdio.h>

int main(void){
	mat_t X= randmat(10, 1), W= randmat(10, 1);
	float Y= activation(X.elements, W.elements, 10);
	printf("Y == %f\n", Y);
	rmmat(&X); rmmat(&W);
	return 0;
}
