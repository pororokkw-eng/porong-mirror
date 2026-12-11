#ifndef PORONG_NODE_H
#define PORONG_NODE_H

#include <stdint.h>
#include <stdarg.h>
#include <stddef.h>

#ifndef PORONG_HASHTABLE_H
#include "Porong/hashtable.h"
#endif

typedef struct PORONG_TYPE_NODE Node;

struct PORONG_TYPE_NODE{
	uint64_t data_key;
	size_t n_relateds;
	Node**relateds;
};

/* Constructor */
Node*mknode(uint64_t data_key, size_t n_relateds, ...);

/* Connect node to node. */
Node*connode(Node*A, Node*B);

/* Print info of a node. */
int printnode(Node*node);

/* Destroyer */
void rmnode(Node*node);

#endif
