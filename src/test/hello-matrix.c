#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "Porong/matrix.h"

int main(void){
	srand(time(NULL));
	mat_t A= randmat(11520, 2160);
	mat_t B= randmat(2160, 11520);
	mat_t C= mkmat(2, 2);
	while(1){
		int mulret= mulmat(&A, 0, &B, 0, &A);
		fprintf(stderr, "%d\n", mulret);
	}
	rmmat(&A); rmmat(&B); rmmat(&C);
	return 0;
}
