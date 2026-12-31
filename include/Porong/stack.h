#ifndef PORONG_STACK_H
#define PORONG_STACK_H

#include <stddef.h>

#ifndef STACK_SIZE
#define STACK_SIZE 128
#endif

struct stack;

struct stack{
	void*  elements[STACK_SIZE];
	size_t top;
};

/* Constructor */
struct stack init_stack(void);

/* Push to the stack. */
int push(
		struct stack *stack,
		void*  element);

/* Pop from the stack. */
int pop(struct stack *stack);

/* Print stack. */
int print_stack(struct stack *stack);

/* Get the top item from the stack. */
void* get_top_stack(struct stack *stack);

#endif
