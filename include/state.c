#include "state.h"

#ifndef PORONG_DICT_H
#include "dict.h"
#endif

#include <stdlib.h>
#include <math.h>
#include <stdio.h>

typedef struct PORONG_TYPE_STATE_PRIVATE StatePrivate;

struct PORONG_TYPE_STATE_PRIVATE{
	size_t size;
	Dict*data;
};

static size_t size(State*this);
static double get(State*this, intptr_t key);
static int set(State*this, intptr_t key, double value);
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
		state.private->data= malloc(sizeof(Dict));
		state.private->size= 0;
	}
	return state;
}

static size_t size(State*this){
	if(!this || !this->private || !this->private->data) return 0;
	return this->private->size;
}
static double get(State*this, intptr_t key){
	double item= NAN;
	if(!this || !this->private || !this->private->data) return item;
	for(size_t i=0; i<(this->private->size); i++){
		if(this->private->data[i].key == key){
			item= this->private->data[i].value;
			break;
		}
	}
	return item;
}
static int set(State*this, intptr_t key, double value){
	if(!this || !this->private || !this->private->data) return 1;
	for(size_t i=0; i<(this->private->size); i++){
		if(this->private->data[i].key == key){
			this->private->data[i].value= value;
			return 0;
		}
	}
	Dict*tmp= realloc(this->private->data, sizeof(Dict)*(this->private->size+1));
	if(!tmp) return 11;
	this->private->data= tmp;
	this->private->data[this->private->size]= (Dict){key, value};
	this->private->size++;
	return 0;
}
static int clear(State*this){
	if(!this || !this->private || !this->private->data) return 1;
	free(this->private->data);
	this->private->data= malloc(sizeof(Dict));
	if(!this->private->data) return 11;
	this->private->size= 0;
	return 0;
}
static int ls(State*this){
	if(!this || !this->private || !this->private->data) return 1;
	for(size_t i=0; i<(this->private->size); i++){
		printf("%zu : %zu : %lf\n", i, this->private->data[i].key, this->private->data[i].value);
	}
	return 0;
}
static void destroy(State*this){
	if(!this) return;
	if(this->private){
		if(this->private->data){
			free(this->private->data);
			this->private->data= NULL;
		}
		free(this->private);
		this->private= NULL;}
	return;
}
