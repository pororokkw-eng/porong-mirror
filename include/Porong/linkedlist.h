#ifndef _PORONG_LINKEDLIST_H
#define _PORONG_LINKEDLIST_H

#include <stddef.h>

struct linknode;

struct linknode{
	void* data;
	struct linknode *next;
};

/* Constructor */
struct linknode* create_new_linknode(void* data);

/* Link the linknodes. */
int link_nodes(
		struct linknode *A,
		struct linknode *B);

/* Unlink the linknodes. */
int unlink_nodes(
		struct linknode *A,
		struct linknode *B_in,
		struct linknode**B_out);

/* Get length of the linked list. */
size_t len_linkedlist(struct linknode *head);

/* Search the node in the linked list by data. */
struct linknode* search_linkedlist(struct linknode *head, void* data);

/* Print the linked list. */
int print_linkedlist(struct linknode *head);

/* Print a linknode. */
int print_linknode(struct linknode *node);

/* Destroyer */
void destroy_linkedlist(struct linknode *head);

#endif  /* _PORONG_LINKEDLIST_H */
