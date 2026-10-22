#include "List.h"

#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <stdio.h>

typedef struct PORONG_TYPE_LIST_PRIVATE ListPrivate;

struct PORONG_TYPE_LIST_PRIVATE{
	size_t length;
	double*items;
};

static size_t len(List*this);
static double get(List*this, const size_t idx);
static int set(List*this, const size_t idx, const double value);
static int push(List*this, const double value);
static int rm(List*this, const size_t idx);
static int clear(List*this);
static int cp(List*this, List*dst);
static int ls(List*this);
static int sort(List*this);

static void swap(double*a, double*b);

static void destroy(List*this);

static ListVtable vtable= {
	.len= len,
	.get= get,
	.set= set,
	.push= push,
	.rm= rm,
	.clear= clear,
	.cp= cp,
	.ls= ls,
	.sort= sort
};

List newList(void){
	List list= {
		.private= malloc(sizeof(ListPrivate)),
		.vtable= &vtable,
		.destroy= destroy
	};
	if(list.private){
		list.private->length= 0;
		list.private->items= malloc(sizeof(double));
	}
	return list;
}

static size_t len(List*this){
	if(!this || !this->private || !this->private->items) return 0;
	return (this->private->length);
}
static double get(List*this, const size_t idx){
	if(!this || !this->private || !this->private->items) return NAN;
	if(idx >= (this->private->length)) return NAN;
	return this->private->items[idx];
}
static int set(List*this, const size_t idx, const double value){
	if(!this || !this->private || !this->private->items) return 1;
	if(idx >= (this->private->length)) return 5;
	this->private->items[idx]= value;
	return 0;
}
static int push(List*this, const double value){
	if(!this || !this->private || !this->private->items) return 1;
	double*tmp= realloc(this->private->items, sizeof(double)*(this->private->length+1));
	if(!tmp) return 11;
	(this->private->items)= tmp;
	this->private->items[(this->private->length++)]= value;
	return 0;
}
static int rm(List*this, const size_t idx){
	if(!this || !this->private || !this->private->items) return 1;
	if(idx >= (this->private->length)) return 5;
	for(size_t i=idx; i<(this->private->length-1); i++){
		this->private->items[i]= this->private->items[i+1];}
	double*tmp= realloc(this->private->items, sizeof(double)*(this->private->length-1));
	if(!tmp) return 11;
	(this->private->items)= tmp;
	this->private->length--;
	return 0;
}
static int clear(List*this){
	if(!this || !this->private || !this->private->items) return 1;
	free(this->private->items);
	(this->private->items)= malloc(sizeof(double));
	if(!this->private->items) return 11;
	(this->private->length)= 0;
	return 0;
}
static int cp(List*this, List*dst){
	if(!this || !this->private || !this->private->items) return 1;
	if(!dst || !dst->private || !dst->private->items) return 2;
	double*tmp= realloc(dst->private->items, sizeof(double)*(this->private->length));
	if(!tmp) return 11;
	(dst->private->items)= tmp;
	memcpy(dst->private->items, this->private->items, sizeof(double)*(this->private->length));
	(dst->private->length)= (this->private->length);
	return 0;
}
static int ls(List*this){
	if(!this || !this->private || !this->private->items) return 1;
	for(size_t i=0; i<(this->private->length); i++){
		printf("%zu : %lf \n", i, (this->private->items[i]));
	}
	return 0;
}
static int sort(List*this){
	if(!this || !this->private || !this->private->items) return 1;
	size_t n= this->private->length;
	for(size_t i=0; i<n; i++){
		for(size_t j=i; j<n; j++){
			double pivot0= this->private->items[i];
			double pivot1= this->private->items[j];
			if(pivot0<pivot1) swap(&pivot0, &pivot1);
		}
	}
	return 0;
}

static void swap(double*a, double*b){
	if(!a || !b) return;
	double tmp= *a;
	*a= *b;
	*b= tmp;
}

static void destroy(List*this){
	if(!this) return;
	if(this->private){
		if(this->private->items){
			free(this->private->items);
			(this->private->items)= NULL;
		}
		free(this->private);
		(this->private)= NULL;
	}
	return;
}
