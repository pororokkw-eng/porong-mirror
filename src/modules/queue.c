#if defined(_MSC_VER) && !defined(__clang__)
#define _CRT_SECURE_NO_WARNINGS
#define _USE_MATH_DEFINES
#define _CRT_NONSTDC_NO_DEPRECATE
#endif

#include "Porong/queue.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Constructor */
struct queue init_queue(void){
	struct queue queue= {0};
	return queue;
}

/* Enqueue to rear. */
int enqueue(
		struct queue *queue,
		void*  element){
	if(!queue) return 1;
	if(queue->rear+1 > QUEUE_SIZE) return 1;

	queue->elements[queue->rear++]= element;

	return 0;
}

/* Dequeue from front. */
int dequeue(struct queue *queue){
	if(!queue) return 1;
	if(queue->front+1 > queue->rear) return 1;

	queue->front++;

	return 0;
}

/* Optimize the queue. */
int optimize_queue(struct queue *queue){
	if(!queue) return 1;
	size_t range= queue->rear - queue->front;
	if(range >= QUEUE_SIZE) return 1;
	memmove(queue->elements, queue->elements+queue->front, sizeof(void*)*range);
	queue->rear-= queue->front;
	queue->front= 0;
	return 0;
}

/* Print the queue. */
int print_queue(struct queue *queue){
	if(!queue) return 1;
	printf("Queue %p:   front: %zu, rear: %zu\n", queue, queue->front, queue->rear);
	for(size_t i=queue->front; i<queue->rear; i++){
		printf("   #%2zu\t%p\n", i-queue->front, queue->elements[i]);
	}
	printf("\n");
	return 0;
}

/* Get the front item from the queue. */
void* get_front_queue(struct queue *queue){
	if(!queue) return NULL;
	return queue->elements[queue->front-1];
}
