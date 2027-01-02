#if defined(_MSC_VER) && !defined(__clang__)
#define _CRT_SECURE_NO_WARNINGS
#define _USE_MATH_DEFINES
#define _CRT_NONSTDC_NO_DEPRECATE
#include <Windows.h>
#define SLEEP(t) (Sleep((t)*1000))
#else
#include <unistd.h>
#define SLEEP(t) (sleep((t)))
#endif

#include "Porong/tree.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "Porong/stack.h"

/* Constructor */
struct treenode* create_new_treenode(void* data){
	struct treenode* treenode= malloc(sizeof(struct treenode));
	treenode->data= data;
	treenode->left= NULL;
	treenode->right= NULL;
	return treenode;
}

/* Connect a treenode to another. */
int connect_treenodes(
		struct treenode *root,
		struct treenode *left,
		struct treenode *right){
	if(!root) return 1;

	root->left=  left;
	root->right= right;

	return 0;
}

/* Search for a path from the tree. */
struct linknode** search_tree(
		struct treenode *root,
		void* data,
		size_t* n_found){
	if(!root || !n_found) return NULL;
	struct stack last= init_stack();
	struct stack path= init_stack();
	struct linknode** paths= malloc(sizeof(struct linknode*));
	if(!paths) return NULL;
	push(&path, (void*)root);
	size_t level= 1;

	while(level>=1){
		struct treenode *tmp= get_top_stack(&last);
		if(root->data == data){
			print_stack(&path);
		}
		if(root->left && tmp != root->left && tmp != root->right){
			level++;
			push(&path, (void*)root->left);
			root= root->left;
		}
		else if(root->right && tmp != root->right){
			level++;
			push(&path, (void*)root->right);
			root= root->right;
		}
		else{
			level--;
			push(&last, (void*)root);
			pop(&path);
			root= (struct treenode*)get_top_stack(&path);
		}
	}

	return paths;
}

/* Print the tree. */
int print_tree(struct treenode *root){
	if(!root) return 1;
	struct stack path= init_stack();
	struct stack last= init_stack();
	push(&path, (void*)root);
	size_t level= 1;
	printf("+ %p\n", root);
	while(level>=1){
		struct treenode *tmp= get_top_stack(&last);
		if(root->left && tmp != root->left && tmp != root->right){
			level++;
			push(&path, (void*)root->left);
			root= root->left;
			for(size_t i=1; i<level; i++) printf("-");
			printf("+ %p\n", root);
		}
		else if(root->right && tmp != root->right){
			level++;
			push(&path, (void*)root->right);
			root= root->right;
			for(size_t i=1; i<level; i++) printf("-");
			printf("+ %p\n", root);
		}
		else{
			level--;
			push(&last, (void*)root);
			pop(&path);
			root= (struct treenode*)get_top_stack(&path);
		}
	}
	printf("\n");
	return 0;
}

/* Destroyer */
void destroy_tree(struct treenode *root){
	if(!root) return;
	struct stack stack= init_stack();
	push(&stack, (void*)root);
	struct treenode *tmp= NULL;
	while(1){
		if(root->left){
			push(&stack, (void*)root->left);
			root= root->left;}
		else if(root->right){
			push(&stack, (void*)root->right);
			root= root->right;}
		else{
			tmp= root;
			pop(&stack);
			root= (struct treenode*)get_top_stack(&stack);
			if(tmp) free(tmp);
			if(root==tmp) break;
			if(root->left == tmp)  root->left= NULL;
			if(root->right == tmp) root->right= NULL;
		}
	}
	return;
}
