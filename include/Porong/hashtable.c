#include "Porong/hashtable.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Internals */
static uint64_t genid(void);
static uint64_t genhash(const void*data, size_t len);

/* Constructors */
Hash*mkhash(void*data, Type type){
	if(!data) return NULL;
	Hash*hash= malloc(sizeof(Hash));
	if(!hash) return NULL;
	(hash->type)= type;
	if(type == NONE)
		(hash->key)= 0;
	else if(type == INTEGER)
		(hash->key)= genhash(data, sizeof(int));
	else if(type == REAL)
		(hash->key)= genhash(data, sizeof(double));
	else if(type == STRING)
		(hash->key)= genhash(data, strlen((const char*)data));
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
HashTable*add_hash_to_hashtbl(HashTable*hashtbl, Hash*hash){
	if(!hashtbl) return NULL;
	if(!hash) return hashtbl;

	/* Expand hashtable when full. */
	if((hashtbl->size)+1 > (hashtbl->capacity)){
		Hash**tmp= realloc(hashtbl->hashes, sizeof(Hash*)*(hashtbl->capacity *2));
		if(!tmp) return hashtbl;
		(hashtbl->hashes)= tmp;
		(hashtbl->capacity)*= 2;}

	/* Sort when inserting. */
	size_t i=0;
	for(i=0; i<(hashtbl->size); i++){
		if(hashtbl->hashes[i]->key > hash->key) break;}
	memmove(hashtbl->hashes+i+1, hashtbl->hashes+i, sizeof(Hash*)*((hashtbl->size)-i));
	(hashtbl->hashes[i])= hash;
	(hashtbl->size)++;
	return hashtbl;
}
HashTable*add_data_to_hashtbl(HashTable*hashtbl, void*data, Type type){
	if(!hashtbl) return NULL;
	if(!data) return hashtbl;

	Hash*hash= mkhash(data, type);
	if(!hash) return hashtbl;

	if(!add_hash_to_hashtbl(hashtbl, hash)){
		rmhash(hash); return hashtbl;}

	return hashtbl;
}

/* Find hash from hashtable. */
Hash*search_hashtbl_by_key(HashTable*hashtbl, uint64_t key){
	if(!hashtbl) return NULL;

	size_t left= 0, right= (hashtbl->size)-1;
	
	while(left<=right){
		size_t mid= (left+right)/2;
		if(hashtbl->hashes[mid]->key == key) return (hashtbl->hashes[mid]);
		else if(hashtbl->hashes[mid]->key < key) left= mid+1;
		else right= mid-1;
	}

	return NULL;
}
uint64_t search_hashtbl_by_data(HashTable*hashtbl, void*data, Type type){
	if(!hashtbl) return 0;
	if(!data) return 0;

	Hash*hash2search= mkhash(data, type);
	if(!hash2search) return 0;

	Hash*hash2cmp= search_hashtbl_by_key(hashtbl, hash2search->key);
	if(!hash2cmp) return 0;

	rmhash(hash2search);
	
	return (hash2cmp->key);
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

/* Print hash and hashtable. */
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
				printf("    %3zu : 0x%016lx : %d\n", (i+1), (hashtbl->hashes[i]->key), *data);}
			else if(hashtbl->hashes[i]->type == REAL){
				double*data= (hashtbl->hashes[i]->data);
				printf("    %3zu : 0x%016lx : %lf\n", (i+1), (hashtbl->hashes[i]->key), *data);}
			else if(hashtbl->hashes[i]->type == STRING){
				char*data= (hashtbl->hashes[i]->data);
				printf("    %3zu : 0x%016lx : \"%s\"\n", (i+1), (hashtbl->hashes[i]->key), data);}
		}
	}
	printf("\n");
	return 0;
}
int printhash(Hash*hash){
	if(!hash) return 1;
	printf("INFO OF HASH %p\n", hash);
	printf("  Key : 0x%016lx\n", (hash->key));
	printf("  Type : 0x%02x\n", (hash->type));
	if((hash->type) == INTEGER){
		int*data= (hash->data);
		printf("  Data : %d\n", *data);}
	else if((hash->type) == REAL){
		double*data= (hash->data);
		printf("  Data : %lf\n", *data);}
	else if((hash->type) == STRING){
		char*data= (hash->data);
		printf("  Data : \"%s\"\n", data);}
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
static uint64_t genid(void){
	static uint64_t id= 0;
	return ++id;
}
/* [Internal] Generate FNV-1a (64-bit) hash. */
static uint64_t genhash(const void*data, size_t len){
	const uint8_t*bytes= (const uint8_t*)data;
	uint64_t hash= 14695981039346656037ULL;		/* FNV offset basis. */
	const uint64_t prime= 1099511628211ULL;		/* FNV prime. */
	
	for(size_t i=0; i<len; i++){
		hash^= bytes[i];
		hash*= prime;}

	return hash;
}
