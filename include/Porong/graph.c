#include "Porong/graph.h"

#include <stdio.h>
#include <stdlib.h>

/* Constructor */
Graph*mkgraph(void){
	Graph*graph= malloc(sizeof(Graph));
	if(!graph) return NULL;

	(graph->hashtbl)= mkhashtbl();
	if(!graph->hashtbl) return graph;
	(graph->size)= 0;
	(graph->capacity)= 1;
	(graph->nodes)= malloc(sizeof(Node*));
	if(!graph->nodes){
		(graph->capacity)= 0;
		return graph;}

	return graph;
}

/* Make new node and add it to graph. */
Graph*add_data_to_graph(Graph*graph, const char*const data){
	if(!graph) return NULL;
	if(!data) return graph;
	if(!graph->hashtbl || !graph->nodes) return graph;

	Hash*hash= mkhash(data);
	if(!hash) return graph;

	Node*node= mknode((hash->key), 0);
	if(!node){
		return graph;}

	/* Expand when nodes capacity is full. */
	if((graph->size)+1 > (graph->capacity)){
		Node**tmp= realloc((graph->nodes), sizeof(Node*)*((graph->capacity)*2));
		if(!tmp) return graph;
		(graph->nodes)= tmp;
		(graph->capacity)*= 2;}

	(graph->nodes[(graph->size)++])= node;

	/* Add the node to graph's hashtable. */
	(graph->hashtbl)= add_hash_to_hashtbl((graph->hashtbl), hash);

	return graph;
}
Graph*add_node_to_graph(Graph*graph, Node*node, const char*const data){
	if(!graph) return NULL;
	if(!node) return graph;

	Hash*hash= mkhash(data);
	if(!hash) return graph;

	/* Expand when nodes capacity is full. */
	if((graph->size)+1 > (graph->capacity)){
		Node**tmp= realloc((graph->nodes), sizeof(Node*)*((graph->capacity)*2));
		if(!tmp) return graph;
		(graph->nodes)= tmp;
		(graph->capacity)*= 2;}

	(graph->nodes[(graph->size)++])= node;

	/* Add the node to graph's hashtable. */
	(graph->hashtbl)= add_hash_to_hashtbl((graph->hashtbl), hash);

	return graph;
}

/* Connect node to node. */
Graph*connect_n2n(Graph*graph, const char*const data_a, const char*const data_b){
	if(!graph) return NULL;
	if(!data_a || !data_b) return graph;

	Hash*hash_a= mkhash(data_a);
	Hash*hash_b= mkhash(data_b);

	Node*A= NULL, *B= NULL;

	/* Search nodes A and B. */
	for(size_t i=0; i<(graph->size); i++){
		if(A && B) break;
		if(graph->nodes[i]->data_key == hash_a->key) A= (graph->nodes[i]);
		if(graph->nodes[i]->data_key == hash_b->key) B= (graph->nodes[i]);}

	if(!A || !B){
		rmhash(hash_a);
		rmhash(hash_b);}

	connode(A, B);

	rmhash(hash_a);
	rmhash(hash_b);

	return graph;
}

/* Print graph. */
int printgraph(Graph*graph){
	if(!graph) return 1;

	printf("INFO OF GRAPH %p\n", graph);
	printf("  Size : %zu\n", (graph->size));
	printf("  Capacity : %zu\n", (graph->capacity));
	printf("  HashTable of Graph : %p\n", (graph->hashtbl));
	printf("--------\n");
	printhashtbl(graph->hashtbl);
	printf("NODES OF GRAPH %p\n", graph);
	for(size_t i=0; i<(graph->size); i++){
		printf("---------\n");
		printnode(graph->nodes[i]);}

	return 0;
}

/* Destroyer */
void rmgraph(Graph*graph){
	if(!graph) return;
	if(graph->hashtbl)
		rmhashtbl(graph->hashtbl);
	if(graph->nodes){
		for(size_t i=0; i<(graph->size); i++)
			rmnode(graph->nodes[i]);
		free(graph->nodes);}
	(graph->size)= (graph->capacity)= 0;
	return;
}

