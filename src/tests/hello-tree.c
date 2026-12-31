#if defined(_MSC_VER) && !defined(__clang__)
#define _CRT_SECURE_NO_WARNINGS
#define _USE_MATH_DEFINES
#define _CRT_NONSTDC_NO_DEPRECATE
#endif

#include <stdio.h>

#include "Porong/tree.h"

int main(void){
	struct treenode* A= create_new_treenode(NULL);
	struct treenode* B= create_new_treenode(NULL);
	struct treenode* C= create_new_treenode(NULL);
	struct treenode* D= create_new_treenode(NULL);
	struct treenode* E= create_new_treenode(NULL);
	struct treenode* F= create_new_treenode(NULL);
	struct treenode* G= create_new_treenode(NULL);
	struct treenode* H= create_new_treenode(NULL);

	connect_treenodes(A, B, C);
	connect_treenodes(B, D, E);
	connect_treenodes(E, F, NULL);
	connect_treenodes(C, NULL, G);
	connect_treenodes(G, H, NULL);

	//search_tree(A, F);
	print_tree(A);

	destroy_tree(A);

	return 0;
}
