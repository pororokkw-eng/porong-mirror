#if defined(_MSC_VER) && !defined(__clang__)
#define _CRT_SECURE_NO_WARNINGS
#define _USE_MATH_DEFINES
#define _CRT_NONSTDC_NO_DEPRECATE
#endif

#include "Porong/linkedlist.h"

#include <stdio.h>
#include <stdlib.h>

/* Constructor */
struct linknode* create_new_linknode(void* data){
	struct linknode *head= malloc(sizeof(struct linknode));
	if(!head) return NULL;
	head->data= data;
	head->next= NULL;
	return head;
}

/* Link the linknodes. */
int link_nodes(
		struct linknode *A,
		struct linknode *B){
	if(!A || !B) return 1;

	struct linknode *ptr= A;
	while(ptr->next) ptr= ptr->next;
	ptr->next= B;

	return 0;
}

/* Unlink the linknodes. */
int unlink_nodes(
		struct linknode *A,
		struct linknode *B_in,
		struct linknode**B_out){
	if(!A || !B_in) return 1;

	struct linknode *ptr= A;
	while(ptr->next != B_in) ptr= ptr->next;
	if(B_out) *B_out= ptr->next;
	else destroy_linkedlist(ptr->next);
	ptr->next= NULL;

	return 0;
}

/* Get length of the linked list. */
size_t len_linkedlist(struct linknode *head){
	if(!head) return 0;
	size_t len= 0;
	struct linknode *ptr= head;
	while(ptr){
		len++;
		ptr= ptr->next;}
	return len;
}

/* Search the node in the linked list by data. */
struct linknode* search_linkedlist(struct linknode *head, void* data){
	if(!head) return NULL;
	struct linknode *ptr= head;
	while(ptr->next){
		if(ptr->data == data) return ptr;
		ptr= ptr->next;}
	return NULL;
}

/* Print the linked list. */
int print_linkedlist(struct linknode *head){
	if(!head) return 1;

	struct linknode *ptr= head;
	printf("Linked List %p:\n", head);
	while(ptr){
		printf("   %p\n", ptr);
		ptr= ptr->next;
	}
	printf("   (end)\n");
	printf("\n");

	return 0;
}

/* Print a linknode. */
int print_linknode(struct linknode *node){
	if(!node) return 1;

	printf("Link Node %p:\n", node);
	printf("   data: %p\n", node->data);
	if(node->next) printf("   next: %p\n", node->next);
	else printf("   next: (null)\n");
	printf("\n");

	return 0;
}

/* Destroyer */
void destroy_linkedlist(struct linknode *head){
	if(!head) return;
	struct linknode *ptr= head;
	while(ptr){
		struct linknode *tmp= ptr;
		ptr= ptr->next;
		free(tmp);}
	return;
}
