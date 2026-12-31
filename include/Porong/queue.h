#ifndef PORONG_QUEUE_H
#define PORONG_QUEUE_H

#include <stddef.h>

#ifndef QUEUE_SIZE
#define QUEUE_SIZE 128
#endif

struct queue;

struct queue{
	void*  elements[QUEUE_SIZE];
	size_t front, rear;	/* 1-based. */
};

/* Constructor */
struct queue init_queue(void);

/* Enqueue to rear. */
int enqueue(
		struct queue *queue,
		void*  element);

/* Dequeue from front. */
int dequeue(struct queue *queue);

/* Optimize the queue. */
int optimize_queue(struct queue *queue);

/* Print the queue. */
int print_queue(struct queue *queue);

/* Get the front item from the queue. */
void* get_front_queue(struct queue *queue);

#endif
