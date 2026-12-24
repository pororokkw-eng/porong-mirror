#ifndef PORONG_NODE_H
#define PORONG_NODE_H

#include <stddef.h>

typedef struct PORONG_TYPE_NODE_LINKEDLIST NodeL;

struct PORONG_TYPE_NODE_LINKEDLIST{
	void*	data;
	NodeL	*next;
};

/* Constructor */
NodeL*	create_new_node(const void* data);

/* Append a node after the list. */
NodeL*	append_node(
		NodeL	*head,
		NodeL	*X);

/* Insert a node before the list. */
NodeL*	insert_node(
		NodeL	*head,
		NodeL	*X);

/* Append a node at the specific index. */
NodeL*	append_node_at(
		NodeL	*head,
		NodeL	*X,
		size_t	idx);

/* Destroyer */
void	destroy_node(NodeL* node);

#endif
