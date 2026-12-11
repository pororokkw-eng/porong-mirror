#include "Porong/node.h"

#include <stdio.h>
#include <stdlib.h>

/* Constructor */
Node*mknode(uint64_t data_id, size_t n_relateds, ...){
	Node*node= malloc(sizeof(Node));
	if(!node) return NULL;
	(node->data_id)= data_id;
	(node->n_relateds)= n_relateds;
	(node->relateds)= malloc(sizeof(Node*)*(node->n_relateds));
	if(!node->relateds){
		(node->data_id)= -1;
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

/* Print info of a node. */
int printnode(Node*node){
	if(!node || !node->relateds) return 1;
	printf("INFO OF NODE %p\n", node);
	printf("  DataID : 0x%016lx\n", (node->data_id));
	printf("  Number of Related Nodes : %zu\n", (node->n_relateds));
	if((node->n_relateds)==0) printf("  (No Related Nodes.)\n");
	else printf("  Related Nodes\n");
	for(size_t i=0; i<(node->n_relateds); i++)
		printf("    %3zu : %p (0x%016lx)\n", (i+1), (node->relateds[i]), (node->relateds[i]->data_id));
	printf("\n");
	return 0;
}

/* Destroyer */
void rmnode(Node*node){
	if(!node) return;
	(node->data_id)= -1;
	(node->n_relateds)= 0;
	if(node->relateds){
		free(node->relateds);
		(node->relateds)= NULL;}
	free(node); node= NULL;
	return;
}
