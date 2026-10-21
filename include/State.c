#include "State.h"

#ifndef PORONG_PAIR_H
#include "Pair.h"
#endif

#include <stdlib.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

typedef struct PORONG_TYPE_STATE_PRIVATE StatePrivate;

struct PORONG_TYPE_STATE_PRIVATE{
	size_t size;
	Pair*data;
};

static size_t size(State*this);
static double get(State*this, const char*const key);
static int set(State*this, const char*const key, double value);
static int clear(State*this);
static int ls(State*this);
static void destroy(State*this);

static StateVtable vtable= {
	.size= size,
	.get= get,
	.set= set,
	.clear= clear,
	.ls= ls
};

State newState(void){
	State state= {
		.private= malloc(sizeof(StatePrivate)),
		.vtable= &vtable,
		.destroy= destroy
	};
	if(state.private){
		state.private->data= malloc(sizeof(Pair));
		state.private->size= 0;
	}
	return state;
}

static size_t size(State*this){
	if(!this || !this->private || !this->private->data) return 0;
	return this->private->size;
}
static double get(State*this, const char*const key){
	double item= NAN;
	if(!this || !this->private || !this->private->data) return item;
	for(size_t i=0; i<(this->private->size); i++){
		char*key2cmp= (this->private->data[i]).vtable->getKey(&this->private->data[i]);
		if(!strcmp(key2cmp, key)){
			item= (this->private->data[i]).vtable->getValue(&this->private->data[i]);
			break;
		}
	}
	return item;
}
static int set(State*this, const char*const key, double value){
	if(!this || !this->private || !this->private->data) return 1;
	for(size_t i=0; i<(this->private->size); i++){
		char*key2cmp= (this->private->data[i]).vtable->getKey(&this->private->data[i]);
		if(!strcmp(key2cmp, key)){
			(this->private->data[i]).vtable->set(&this->private->data[i], value);
			return 0;}
	}
	Pair*tmp= realloc(this->private->data, sizeof(Pair)*(this->private->size+1));
	if(!tmp) return 11;
	this->private->data= tmp;
	(this->private->data[this->private->size])= newPair(key, value);
	this->private->size++;
	return 0;
}
static int clear(State*this){
	if(!this || !this->private || !this->private->data) return 1;
	free(this->private->data);
	this->private->data= malloc(sizeof(Pair));
	if(!this->private->data) return 11;
	this->private->size= 0;
	return 0;
}
static int ls(State*this){
	if(!this || !this->private || !this->private->data) return 1;
	for(size_t i=0; i<(this->private->size); i++){
		char*key= (this->private->data[i]).vtable->getKey(&this->private->data[i]);
		double value= (this->private->data[i]).vtable->getValue(&this->private->data[i]);
		printf("%zu : %s -> %lf \n", i, key, value);
	}
	return 0;
}
static void destroy(State*this){
	if(!this) return;
	if(this->private){
		if(this->private->data){
			for(size_t i=0; i<(this->private->size); i++)
				(this->private->data[i]).destroy(&this->private->data[i]);
			free(this->private->data);
			this->private->data= NULL;
		}
		free(this->private);
		this->private= NULL;}
	return;
}
