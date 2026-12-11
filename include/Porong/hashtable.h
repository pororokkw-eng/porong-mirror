#ifndef PORONG_HASHTABLE_H
#define PORONG_HASHTABLE_H

#include <stdint.h>
#include <stddef.h>

typedef struct PORONG_TYPE_HASH Hash;
typedef struct PORONG_TYPE_HASHTABLE HashTable;

typedef enum{
	NONE,
	INTEGER,
	REAL,
	STRING,
} Type;

struct PORONG_TYPE_HASH{
	uint64_t key;
	char*data;
};
struct PORONG_TYPE_HASHTABLE{
	size_t size, capacity;
	Hash**hashes;
};

/* Constructors */
Hash*mkhash(const char*data);
HashTable*mkhashtbl(void);

/* Add a hash to hashtable. */
HashTable*add_hash_to_hashtbl(HashTable*hashtbl, Hash*hash);
HashTable*add_data_to_hashtbl(HashTable*hashtbl, const char*data);

/* Find hash from hashtable. */
Hash*search_hashtbl_by_key(HashTable*hashtbl, const uint64_t key);
uint64_t get_hashkey(HashTable*hashtbl, const char*data);

/* Get the data from a key. */
char*get_data_from_hash(Hash*hash);

/* Print hash and hashtable. */
int printhashtbl(HashTable*hashtbl);
int printhash(Hash*hash);

/* Destroyers */
void rmhash(Hash*hash);
void rmhashtbl(HashTable*hashtbl);

#endif
