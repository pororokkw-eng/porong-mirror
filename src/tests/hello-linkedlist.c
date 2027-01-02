#include "Porong/linkedlist.h"
#include <stdio.h>

int main(void){
	int data[]= {1, 2, 3, 4, 5, 6, 7, 8, 9};
	struct linknode *list= create_new_linknode((void*)&data[0]);
	if(!list) return 1;
	printf("(main) Initialize linked list.\n");
	print_linknode(list);

	printf("(main) Append nodes. \n");
	for(int i=0; i<7; i++){
		struct linknode *node= create_new_linknode((void*)&data[i]);
		print_linknode(node);
		link_nodes(list, node);
		print_linkedlist(list);
	}

	printf("(main) Split the list. \n");
	struct linknode *newlist= NULL;
	unlink_nodes(list, list->next->next, &newlist);
	print_linkedlist(list);
	print_linkedlist(newlist);

	printf("(main) Insert new node to the list. \n");
	struct linknode *newnode= create_new_linknode((void*)&data[8]);
	if(!newnode){
		printf("(main) Error!\n");
		printf("(main) Destroy the lists. \n");
		destroy_linkedlist(list);
		destroy_linkedlist(newlist);
		return 1;}
	struct linknode *tmp= NULL;
	unlink_nodes(newlist, newlist->next->next, &tmp);
	link_nodes(newlist, newnode);
	link_nodes(newlist, tmp);
	print_linkedlist(newlist);

	printf("(main) Destroy the lists. \n");
	destroy_linkedlist(list);
	destroy_linkedlist(newlist);
	return 0;
}
