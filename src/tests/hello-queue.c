#if defined(_MSC_VER) && !defined(__clang__)
#define _CRT_SECURE_NO_WARNINGS
#define _USE_MATH_DEFINES
#define _CRT_NONSTDC_NO_DEPRECATE
#endif

#include "Porong/queue.h"

int main(void){
	struct queue queue= init_queue();

	int A= 1;
	int B= 2;
	int C= 3;
	int D= 4;

	enqueue(&queue, (void*)&A);
	print_queue(&queue);
	enqueue(&queue, (void*)&B);
	print_queue(&queue);
	enqueue(&queue, (void*)&C);
	print_queue(&queue);
	enqueue(&queue, (void*)&D);
	print_queue(&queue);

	dequeue(&queue);
	print_queue(&queue);
	dequeue(&queue);
	print_queue(&queue);

	optimize_queue(&queue);
	print_queue(&queue);

	return 0;
}
