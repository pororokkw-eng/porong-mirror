#ifndef PORONG_GRAPH_H
#define PORONG_GRAPH_H

#ifndef PORONG_NODE_H
#include "Porong/node.h"
#endif

#include <stddef.h>

typedef struct PORONG_TYPE_GRAPH Graph;

struct PORONG_TYPE_GRAPH{
	size_t size, capacity;
	HashTable*hashtbl;
	Node**nodes;
};

/* Constructor */
Graph*mkgraph(void);

/* Make new node and add it to graph. */
Graph*add_data_to_graph(Graph*graph, const char*const data);
Graph*add_node_to_graph(Graph*graph, Node*node, const char*const data);

/* Connect node to node. */
Graph*connect_n2n(Graph*graph, const char*const data_a, const char*const data_b);

/* Print graph. */
int printgraph(Graph*graph);

/* Destroyer */
void rmgraph(Graph*graph);

#endif
