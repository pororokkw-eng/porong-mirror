#ifndef _PORONG_STACK_H
#define _PORONG_STACK_H

#include <stddef.h>

#ifdef CONFIG_USE_SAME_SIZE
#ifndef SIZE
#define SIZE 128
#endif  /* ifndef SIZE */
#else   /* CONFIG_USE_SAME_SIZE */
#define SIZE 64
#endif  /* CONFIG_USE_SAME_SIZE */

#ifndef STACK_SIZE
#define STACK_SIZE SIZE
#endif  /* STACK_SIZE */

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

#endif  /* _PORONG_STACK_H */
