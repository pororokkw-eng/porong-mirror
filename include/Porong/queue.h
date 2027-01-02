#ifndef _PORONG_QUEUE_H
#define _PORONG_QUEUE_H

#include <stddef.h>

#ifdef CONFIG_USE_SAME_SIZE
#ifndef SIZE
#define SIZE 128
#endif  /* ifndef SIZE */
#else   /* CONFIG_USE_SAME_SIZE */
#define SIZE 64
#endif  /* CONFIG_USE_SAME_SIZE */

#ifndef QUEUE_SIZE
#define QUEUE_SIZE SIZE
#endif  /* QUEUE_SIZE */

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

#endif  /* _PORONG_QUEUE_H */
