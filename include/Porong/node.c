#include "Porong/node.h"

#include <stdlib.h>

/* Constructor */
NodeL*	create_new_node(const void* data){
	NodeL	*node= malloc(sizeof(NodeL));
	if(!node) return NULL;

	(node->data)= data;
	(node->next)= NULL;

	return node;
}

/* Append a node after the list. */
NodeL*	append_node(
		NodeL	*head,
		NodeL	*X){
	if(!head) return NULL;
	if(!X) return head;

	NodeL	*ptr= head;

	/* Search for the last node of the list. */
	while(ptr->next) ptr= (ptr->next);

	/* Assign the node X to the next of the last. */
	(ptr->next)= X;

	return head;
}

/* Insert a node before the list. */
NodeL*	insert_node(
		NodeL	*head,
		NodeL	*X){
	if(!head) return NULL;
	if(!X || X->next) return head;

	/* Assign head to the next of the node X. */
	(X->next)= head;

	return X;
}

/* Append a node at the specific index. */
NodeL*	append_node_at(
		NodeL	*head,
		NodeL	*X,
		size_t	idx){
	if(!head) return NULL;
	if(!X) return head;

	NodeL	*ptr= head;

	/* Search for the place. */
	for(int i=0; i<idx; i++){
		if(!ptr) return head;
		ptr= (ptr->next);
	}

	(X->next)= (p->next);
	(p->next)= X;

	return head;
}

/* Destroyer */
void	destroy_node(NodeL* node){
	if(!node) return;
	while(node){
		NodeL*	tmp= node;
		node= (node->next);
		free(tmp);
	}
	return;
}
