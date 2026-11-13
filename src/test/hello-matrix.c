#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "Porong/matrix.h"

int main(void){
	srand(time(NULL));
	mat_t A= randmat(2000, 2000);
	mat_t B= randmat(2000, 2000);
	mat_t C= mkmat(2, 2);
	while(1){
		mulmat(&A, 0, &B, 0, &A);
	}
	rmmat(&A); rmmat(&B); rmmat(&C);
	return 0;
}
