#include "Porong/hashtable.h"

#include <stdio.h>
#include <stdlib.h>

/* Internals */
static int32_t genid(void);

/* Constructors */
Hash*mkhash(void*data, Type type){
	if(!data) return NULL;
	Hash*hash= malloc(sizeof(Hash));
	if(!hash) return NULL;
	(hash->key)= genid();
	(hash->type)= type;
	(hash->data)= data;
	return hash;
}
HashTable*mkhashtbl(void){
	HashTable*hashtbl= malloc(sizeof(HashTable));
	if(!hashtbl) return NULL;
	(hashtbl->size)= 0;
	(hashtbl->capacity)= 1;
	(hashtbl->hashes)= malloc(sizeof(Hash*));
	if(!hashtbl->hashes){
		free(hashtbl);
		return NULL;}
	return hashtbl;
}

/* Add a hash to hashtable. */
HashTable*add2hashtbl(HashTable*hashtbl, Hash*hash){
	if(!hashtbl) return NULL;
	if(!hash) return hashtbl;

	/* Expand hashtable when full. */
	if((hashtbl->size)+1 > (hashtbl->capacity)){
		Hash**tmp= realloc(hashtbl->hashes, sizeof(Hash*)*(hashtbl->capacity *2));
		if(!tmp) return hashtbl;
		(hashtbl->hashes)= tmp;
		(hashtbl->capacity)*= 2;}

	(hashtbl->hashes[(hashtbl->size)++])= hash;
	return hashtbl;
}

/* Find hash from hashtable. */
Hash*search_hashtbl_by_key(HashTable*hashtbl, int32_t key){
	if(!hashtbl) return NULL;
	for(size_t i=0; i<(hashtbl->size); i++){
		if(hashtbl->hashes[i]->key == key) return hashtbl->hashes[i];}
	return NULL;
}

/* Get the type and data from a key. */
Type get_type_from_hash(Hash*hash){
	if(!hash) return NONE;
	return (hash->type);
}
void*get_data_from_hash(Hash*hash){
	if(!hash) return NULL;
	return (hash->data);
}

/* Print hashtable. */
int printhashtbl(HashTable*hashtbl){
	if(!hashtbl || !hashtbl->hashes) return 1;
	printf("INFO OF HASHTABLE %p\n", hashtbl);
	printf("  Size : %zu\n", (hashtbl->size));
	printf("  Capacity : %zu\n", (hashtbl->capacity));
	printf("  Hashes\n");
	for(size_t i=0; i<(hashtbl->size); i++){
		if(hashtbl->hashes[i]){
			if(hashtbl->hashes[i]->type == INTEGER){
				int*data= (hashtbl->hashes[i]->data);
				printf("    %3zu : 0x%08x : %d\n", (i+1), (hashtbl->hashes[i]->key), *data);}
			else if(hashtbl->hashes[i]->type == REAL){
				double*data= (hashtbl->hashes[i]->data);
				printf("    %3zu : 0x%08x : %lf\n", (i+1), (hashtbl->hashes[i]->key), *data);}
			else if(hashtbl->hashes[i]->type == STRING){
				char*data= (hashtbl->hashes[i]->data);
				printf("    %3zu : 0x%08x : \"%s\"\n", (i+1), (hashtbl->hashes[i]->key), data);}
		}
	}
	printf("\n");
	return 0;
}

/* Destroyers */
void rmhash(Hash*hash){
	if(!hash) return;
	free(hash); hash= NULL;
	return;
}
void rmhashtbl(HashTable*hashtbl){
	if(!hashtbl) return;
	if(hashtbl->hashes){
		for(size_t i=0; i<(hashtbl->size); i++)
			rmhash(hashtbl->hashes[i]);
		free(hashtbl->hashes);
		(hashtbl->hashes)= NULL;}
	(hashtbl->size)= (hashtbl->capacity)= 0;
	free(hashtbl); hashtbl= NULL;
	return;
}

/* [Internal] Generate sequential ID. */
static int32_t genid(void){
	static int32_t id= 0;
	return ++id;
}
