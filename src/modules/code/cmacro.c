#if defined(_MSC_VER) && !defined(__clang__)
#define _CRT_SECURE_NO_WARNINGS
#define _USE_MATH_DEFINES
#define _CRT_NONSTDC_NO_DEPRECATE
#endif

#include "Porong/code/cmacro.h"

#include <string.h>
#include <stdlib.h>

/* Internals */
static struct cmacro_def* new_cmacro_def(
		char* identifier,
		char* expansion);
static void destroy_cmacro_def(struct cmacro_def *def);

struct cmacro init_cmacro(void){
	struct cmacro cmacro= {0};
	cmacro.n_definitions= 0;
	cmacro.definitions= malloc(sizeof(struct cmacro_def*));
	if(!cmacro.definitions) return cmacro;
	return cmacro;
}

int cmacro_define(
		struct cmacro *cmacro,
		char* identifier,
		char* expansion){
	if(!cmacro || !identifier || !expansion) return 1;
	if(!cmacro->definitions) return 1;

	for(size_t i=0; i<cmacro->n_definitions; i++){
		if(strcmp(cmacro->definitions[i]->identifier, identifier)==0)
			cmacro->definitions[i]->defined= true;
	}
	
	struct cmacro_def** tmp= realloc(cmacro->definitions,
			sizeof(struct cmacro_def*)*(cmacro->n_definitions+1));
	if(!tmp) return 5;
	cmacro->definitions= tmp;
	cmacro->definitions[cmacro->n_definitions++]=
		new_cmacro_def(identifier, expansion);

	return 0;
}
bool cmacro_defined(
		struct cmacro *cmacro,
		char* identifier){
	if(!cmacro || !identifier) return 0;
	if(!cmacro->definitions) return 0;
	for(size_t i=0; i<cmacro->n_definitions; i++){
		if(strcmp(cmacro->definitions[i]->identifier, identifier)==0)
			return cmacro->definitions[i]->defined;
	}
	return 0;
}
int cmacro_undefine(
		struct cmacro *cmacro,
		char* identifier){
	if(!cmacro || !identifier) return 1;
	if(!cmacro->definitions) return 1;
	for(size_t i=0; i<cmacro->n_definitions; i++){
		if(strcmp(cmacro->definitions[i]->identifier, identifier)==0 &&
				cmacro->definitions[i]->defined)
			cmacro->definitions[i]->defined= false;
	}
	return 0;
}

void destroy_cmacro(struct cmacro *cmacro){
	if(!cmacro) return;
	if(cmacro->definitions){
		for(size_t i=0; i<cmacro->n_definitions; i++)
			destroy_cmacro_def(cmacro->definitions[i]);
		free(cmacro->definitions);
	}
	return;
}

static struct cmacro_def* new_cmacro_def(
		char* identifier,
		char* expansion){
	if(!identifier || !expansion) return NULL;
	struct cmacro_def *def= malloc(sizeof(struct cmacro_def));
	if(!def) return NULL;

	def->defined= 1;
	def->identifier= strdup(identifier);
	def->expansion= strdup(expansion);

	return def;
}
static void destroy_cmacro_def(struct cmacro_def *def){
	if(!def) return;
	if(def->identifier) free(def->identifier);
	if(def->expansion) free(def->expansion);
	free(def);
	return;
}
