#include "Porong/node.h"

#include <stdio.h>

int main(){
	HashTable*hashtbl= mkhashtbl();

	hashtbl= add_data_to_hashtbl(hashtbl, "Pororo");
	hashtbl= add_data_to_hashtbl(hashtbl, "Petty");
	hashtbl= add_data_to_hashtbl(hashtbl, "Harry");
	hashtbl= add_data_to_hashtbl(hashtbl, "Penguin");
	hashtbl= add_data_to_hashtbl(hashtbl, "Linux");
	hashtbl= add_data_to_hashtbl(hashtbl, "Tux");
	hashtbl= add_data_to_hashtbl(hashtbl, "Ubuntu");
	hashtbl= add_data_to_hashtbl(hashtbl, "Debian");
	hashtbl= add_data_to_hashtbl(hashtbl, "Arch");
	hashtbl= add_data_to_hashtbl(hashtbl, "Android");

	printhashtbl(hashtbl);

	Node*A= mknode(get_hashkey(hashtbl, "Pororo"), 0);
	Node*B= mknode(get_hashkey(hashtbl, "Petty"), 1, A);

	printnode(A);
	printnode(B);

	rmnode(A);
	rmnode(B);

	rmhashtbl(hashtbl);

	return 0;
}
