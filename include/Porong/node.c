#include "Porong/node.h"

#include <stdio.h>
#include <stdlib.h>

/* Constructor */
Node*mknode(uint64_t data_key, size_t n_relateds, ...){
	Node*node= malloc(sizeof(Node));
	if(!node) return NULL;
	(node->data_key)= data_key;
	(node->n_relateds)= n_relateds;
	if(n_relateds == 0) (node->relateds)= malloc(sizeof(Node*));
	else (node->relateds)= malloc(sizeof(Node*)*(node->n_relateds));
	if(!node->relateds){
		(node->data_key)= -1;
		(node->n_relateds)= 0;
		return NULL;}

	/* Assign `node->relateds` from `...`. */
	va_list relateds;
	va_start(relateds, n_relateds);
	for(size_t i=0; i<(node->n_relateds); i++){
		(node->relateds[i])= va_arg(relateds, Node*);
		/* Prevent assigning NULL node. */
		if(!node->relateds[i]){
			(node->n_relateds)--;
			i--;}
	}
	va_end(relateds);

	return node;
}

/* Connect node to node. */
Node*connode(Node*A, Node*B){
	if(!A) return NULL;
	if(!B) return A;

	Node**tmp= realloc((A->relateds), sizeof(Node*)*((A->n_relateds)+1));
	if(!tmp) return A;
	(A->relateds)= tmp;
	(A->relateds[(A->n_relateds)++])= B;

	return A;
}

/* Print info of a node. */
int printnode(Node*node){
	if(!node || !node->relateds) return 1;
	printf("INFO OF NODE %p\n", node);
	printf("  Data Hash Key : 0x%016lx\n", (node->data_key));
	printf("  Number of Related Nodes : %zu\n", (node->n_relateds));
	if((node->n_relateds)==0) printf("  (No Related Nodes.)\n");
	else printf("  Related Nodes\n");
	for(size_t i=0; i<(node->n_relateds); i++)
		printf("    %3zu : %p (0x%016lx)\n", (i+1), (node->relateds[i]), (node->relateds[i]->data_key));
	printf("\n");
	return 0;
}

/* Destroyer */
void rmnode(Node*node){
	if(!node) return;
	(node->data_key)= 0;
	(node->n_relateds)= 0;
	if(node->relateds){
		free(node->relateds);
		(node->relateds)= NULL;}
	free(node); node= NULL;
	return;
}
