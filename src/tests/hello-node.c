#include "Porong/node.h"

int main(){
	HashTable*hashtbl= mkhashtbl();
	int a= 12, b= 32;
	double c= 3.14;
	char d[]= "Pororo";
	char e[]= "Petty";
	Hash*hashA= mkhash(&a, INTEGER);
	Hash*hashB= mkhash(&b, INTEGER);
	Hash*hashC= mkhash(&c, REAL);
	Hash*hashD= mkhash(&d, STRING);
	Hash*hashE= mkhash(&e, STRING);
	hashtbl= add2hashtbl(hashtbl, hashA);
	hashtbl= add2hashtbl(hashtbl, hashB);
	hashtbl= add2hashtbl(hashtbl, hashC);
	hashtbl= add2hashtbl(hashtbl, hashD);
	hashtbl= add2hashtbl(hashtbl, hashE);

	Node*A= mknode(0, 0);
	Node*B= mknode(1, 1, A);
	Node*C= mknode(2, 2, A, B);
	Node*D= mknode(3, 2, A, C);

	printhashtbl(hashtbl);

	printnode(A);
	printnode(B);
	printnode(C);
	printnode(D);

	rmnode(A);
	rmnode(B);
	rmnode(C);
	rmnode(D);

	rmhashtbl(hashtbl);

	return 0;
}
