#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "Porong/matrix.h"

int main(void){
	srand(time(NULL));
	mat_t A= randmat(5000, 5000);
	mat_t B= randmat(5000, 5000);
	mat_t C= mkmat(2, 4);
	//for(int i=0; i<10; i++){
	int i= 0;
	while(1){
		i++;
		printf("%d\n", i);
		mulmat(&A, 0, &B, 0, &C);
		mulmat(&C, 1, &B, 1, &A);
		mulmat(&A, 1, &B, 0, &C);
		mulmat(&A, 0, &B, 1, &C);
	}
	rmmat(&A); rmmat(&B); rmmat(&C);
	return 0;
}
