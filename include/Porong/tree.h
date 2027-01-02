#ifndef _PORONG_TREE_H
#define _PORONG_TREE_H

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
struct linknode** search_tree(
		struct treenode *root,
		void* data,
		size_t* n_found);

/* Print the tree. */
int print_tree(struct treenode *root);

/* Destroyer */
void destroy_tree(struct treenode *root);

#endif  /* _PORONG_TREE_H */
