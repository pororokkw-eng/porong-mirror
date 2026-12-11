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
	Type type;
	void*data;
};
struct PORONG_TYPE_HASHTABLE{
	size_t size, capacity;
	Hash**hashes;
};

/* Constructors */
Hash*mkhash(void*data, Type type);
HashTable*mkhashtbl(void);

/* Add a hash to hashtable. */
HashTable*add_hash_to_hashtbl(HashTable*hashtbl, Hash*hash);
HashTable*add_data_to_hashtbl(HashTable*hashtbl, void*data, Type type);

/* Find hash from hashtable. */
Hash*search_hashtbl_by_key(HashTable*hashtbl, uint64_t key);
uint64_t search_hashtbl_by_data(HashTable*hashtbl, void*data, Type type);

/* Get the type and data from a key. */
Type get_type_from_hash(Hash*hash);
void*get_data_from_hash(Hash*hash);

/* Print hash and hashtable. */
int printhashtbl(HashTable*hashtbl);
int printhash(Hash*hash);

/* Destroyers */
void rmhash(Hash*hash);
void rmhashtbl(HashTable*hashtbl);

#endif
