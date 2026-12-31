#ifndef PORONG_TREE_H
#define PORONG_TREE_H

#include "Porong/linkedlist.h"

struct treenode;

struct treenode{
	void* data;
	struct treenode *left, *right;
};

/* Constructor */
struct treenode* create_new_treenode(void* data);

/* Connect a treenode to another. */
int connect_treenodes(
		struct treenode *root,
		struct treenode *left,
		struct treenode *right);

/* Search for a path from the tree. */

/* Print the tree. */
int print_tree(struct treenode *root);

/* Destroyer */
void destroy_tree(struct treenode *root);

#endif
