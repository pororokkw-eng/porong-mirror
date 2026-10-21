#include "Pair.h"

#include <stdlib.h>
#include <math.h>
#include <string.h>

typedef struct PORONG_TYPE_PAIR_PRIVATE PairPrivate;

struct PORONG_TYPE_PAIR_PRIVATE{
	String key;
	double value;
};

static char*getKey(Pair*this);
static double getValue(Pair*this);
static int set(Pair*this, const double value);

static void destroy(Pair*this);

static PairVtable vtable= {
	.getKey= getKey,
	.getValue= getValue,
	.set= set
};

Pair newPair(const char*const key, const double value){
	Pair pair= {
		.private= malloc(sizeof(PairPrivate)),
		.vtable= &vtable,
		.destroy= destroy};
	if(pair.private){
		(pair.private->key)= newString(key);
		(pair.private->value)= value;}
	return pair;
}

static char*getKey(Pair*this){
	if(!this || !this->private) return NULL;
	char*key= (this->private->key).vtable->get(&this->private->key);
	return key;
}
static double getValue(Pair*this){
	if(!this || !this->private) return NAN;
	return (this->private->value);
}
static int set(Pair*this, const double value){
	if(!this || !this->private) return 1;
	(this->private->value)= value;
	return 0;
}

static void destroy(Pair*this){
	if(!this) return;
	if(this->private){
		(this->private->key).destroy(&this->private->key);
		free(this->private);
		(this->private)= NULL;}
	return;
}
