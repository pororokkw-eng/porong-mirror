#ifndef _PORONG_GRAPH_H
#define _PORONG_GRAPH_H

#include "Porong/linkedlist.h"

struct graphnode;

struct graphnode{
	void* data;
	struct linknode *in_adj;
	struct linknode *out_adj;
}

/* Constructor */
struct graphnode* create_new_graphnode(void* data);

/* Connect nodes. */

/* Disconnect nodes. */

/* Destroyer */
void destroy_graph(struct graphnode *node);

#endif  /* _PORONG_GRAPH_H */
