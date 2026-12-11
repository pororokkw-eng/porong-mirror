#include "Porong/node.h"

#include <stdio.h>

int main(){
	HashTable*hashtbl= mkhashtbl();
	int a= 12, b= 32;
	double c= 3.14;
	char d[]= "Pororo";
	char e[]= "Petty";
	
	hashtbl= add_data_to_hashtbl(hashtbl, &a, INTEGER);
	hashtbl= add_data_to_hashtbl(hashtbl, &b, INTEGER);
	hashtbl= add_data_to_hashtbl(hashtbl, &c, REAL);
	hashtbl= add_data_to_hashtbl(hashtbl, &d, STRING);
	hashtbl= add_data_to_hashtbl(hashtbl, &e, STRING);

	printhashtbl(hashtbl);

	Hash*t= search_hashtbl_by_key(hashtbl, 0x4dcff574d71681d5);
	printhash(t);

	Node*A= mknode(search_hashtbl_by_data(hashtbl, &a, INTEGER), 0);
	Node*B= mknode(search_hashtbl_by_data(hashtbl, &b, INTEGER), 1, A);
	Node*C= mknode(search_hashtbl_by_data(hashtbl, &c, REAL), 2, A, B);
	Node*D= mknode(search_hashtbl_by_data(hashtbl, &d, STRING), 2, A, C);
	Node*E= mknode(search_hashtbl_by_data(hashtbl, &e, STRING), 3, A, C, D);

	printnode(A);
	printnode(B);
	printnode(C);
	printnode(D);
	printnode(E);

	rmnode(A);
	rmnode(B);
	rmnode(C);
	rmnode(D);
	rmnode(E);

	rmhashtbl(hashtbl);

	return 0;
}
