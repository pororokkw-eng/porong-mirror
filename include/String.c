#include "String.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

typedef struct PORONG_TYPE_STRING_PRIVATE StringPrivate;

struct PORONG_TYPE_STRING_PRIVATE{
	size_t length;
	char*value;
};

static size_t len(String*this);
static char*get(String*this);
static int set(String*this, const char*const value);
static int cat(String*this, const char*const str);
static int head(String*this, const size_t count);
static int tail(String*this, const size_t count);
static int cp(String*this, String*dst);
static char*grep(String*this, const char*const str);

static void destroy(String*this);

static StringVtable vtable= {
	.len= len,
	.get= get,
	.set= set,
	.cat= cat,
	.head= head,
	.tail= tail,
	.cp= cp,
	.grep= grep
};

String newString(const char*const value){
	String string= {
		.private= malloc(sizeof(StringPrivate)),
		.vtable= &vtable,
		.destroy= destroy};
	if(string.private && value){
		string.private->length= strlen(value);
		string.private->value= malloc(strlen(value)+1);
		strcpy(string.private->value, value);}
	else if(string.private){
		string.private->length= 0;
		string.private->value= malloc(1);}
	return string;
}

static size_t len(String*this){
	if(!this || !this->private || !this->private->value) return 0;
	return (this->private->length);
}
static char*get(String*this){
	if(!this || !this->private || !this->private->value) return NULL;
	return (this->private->value);
}
static int set(String*this, const char*const value){
	if(!this || !this->private || !this->private->value) return 1;
	if(!value) return 2;
	char*tmp= realloc(this->private->value, strlen(value)+1);
	if(!tmp) return 11;
	(this->private->value)= tmp;
	strcpy(this->private->value, value);
	this->private->value[strlen(value)]= 0;
	(this->private->length)= strlen(this->private->value);
	return 0;
}
static int cat(String*this, const char*const str){
	if(!this || !this->private || !this->private->value) return 1;
	if(!str) return 2;
	char*tmp= realloc(this->private->value,
			(this->private->length)+strlen(str)+1);
	if(!tmp) return 11;
	(this->private->value)= tmp;
	strcpy(this->private->value +(this->private->length), str);
	this->private->value[this->private->length+strlen(str)]= 0;
	(this->private->length)+= strlen(str);
	return 0;
}
static int head(String*this, const size_t count){
	if(!this || !this->private || !this->private->value) return 1;
	char*tmp= realloc(this->private->value, count+1);
	if(!tmp) return 11;
	(this->private->value)= tmp;
	this->private->value[count]= 0;
	(this->private->length)= count;
	return 0;
}
static int tail(String*this, const size_t count){
	if(!this || !this->private || !this->private->value) return 1;
	char*start= (this->private->value) +(this->private->length) -count;
	memmove(this->private->value, start, count+1);
	char*tmp= realloc(this->private->value, count+1);
	if(!tmp) return 11;
	(this->private->value)= tmp;
	this->private->value[count]= 0;
	(this->private->length)= count;
	return 0;
}
static int cp(String*this, String*dst){
	if(!this || !this->private || !this->private->value) return 1;
	if(!dst || !dst->private || !dst->private->value) return 2;
	char*tmp= realloc(dst->private->value, (this->private->length)+1);
	if(!tmp) return 11;
	(dst->private->value)= tmp;
	strcpy(dst->private->value, this->private->value);
	dst->private->value[this->private->length]= 0;
	(dst->private->length)= (this->private->length);
	return 0;
}
static char*grep(String*this, const char*const str){
	static char*cursor= NULL;
	if(this && this->private && this->private->value) cursor= (this->private->value);
	if(!str) return NULL;
	for(size_t i=0; i<(strlen(cursor)-strlen(str)); i++){
		printf("%s\n", cursor);
		if(!strncmp(cursor, str, strlen(str))){
			cursor++;
			return (cursor-1);}
		cursor++;
	}
	return NULL;
}

static void destroy(String*this){
	if(!this) return;
	if(this->private){
		if(this->private->value){
			free(this->private->value);
			(this->private->value)= NULL;}
		free(this->private);
		(this->private)= NULL;}
	return;
}
