#if defined(_MSC_VER) && !defined(__clang__)
#define _CRT_SECURE_NO_WARNINGS
#define _USE_MATH_DEFINES
#define _CRT_NONSTDC_NO_DEPRECATE
#endif

#include "Porong/stack.h"
#include <stdio.h>

/* Constructor */
struct stack init_stack(void){
	struct stack stack= {0};
	return stack;
}

/* Push to the stack. */
int push(
		struct stack *stack,
		void*  element){
	if(!stack)   return 1;
	if(!element) return 1;

	if(stack->top+1 > STACK_SIZE) return 1;

	//printf("(push) bef stack->top= %zu\n", stack->top);
	stack->elements[stack->top++]= element;
	//printf("(push) aft stack->top= %zu\n", stack->top);

	return 0;
}

/* Pop from the stack. */
int pop(struct stack *stack){
	if(!stack)   return 1;
	if(stack->top-1 <= 0) return 1;

	//printf("(pop) bef stack->top= %zu\n", stack->top);
	stack->top--;
	//printf("(pop) aft stack->top= %zu\n", stack->top);
	return 0;
}

/* Print stack. */
int print_stack(struct stack *stack){
	if(!stack) return 1;
	printf("Stack %p:   top: %zu\n", stack, stack->top);
	for(size_t i=stack->top; i>0; i--){
		printf("   #%2zu\t%p\n", stack->top-i, stack->elements[i-1]);
	}
	printf("\n");
	return 0;
}

void* get_top_stack(struct stack *stack){
	if(!stack) return NULL;
	if(stack->top==0) return NULL;
	return stack->elements[stack->top-1];
}
