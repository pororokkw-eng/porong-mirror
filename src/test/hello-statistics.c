#ifndef PORONG_STATISTICS_H
#include "Statistics.h"
#endif

#include <stdio.h>

int main(void){
	Statistics stat= initStatistics();
	List X= newList();
	X.vtable->push(&X, 1.0);
	X.vtable->push(&X, 2.0);
	X.vtable->push(&X, 3.0);
	X.vtable->push(&X, 4.0);
	X.vtable->push(&X, 7.0);
	printf("mean == %lf \n", stat.mean(&X));
	printf("median == %lf \n", stat.median(&X));
	X.destroy(&X);
	return 0;
}
