#include "Porong/string/string.h"

#include <string.h>
#include <string.h>

TypeStr Str(const char*const string){
	TypeStr S= {
		.length= 0,
		.value= malloc(sizeof(int))};
	if(string) ChangeStr(&S, string);
	return S;
}

int ChangeStr(TypeStr*S, const char*const string){
	if(!S || !S->value) return 1;
	int*tmpV= realloc(S->value, sizeof(int)*strlen(string)+1);
	if(!tmpV) return 11;
	S->value= tmpV;
	strcpy(S->value, string);
	*(S->value +strlen(string))= 0;
	S->length= strlen(string);
	return 0;
}

int Str2Mat(TypeMat*M, TypeStr*S){
	if(!S || !S->value) return 1;
	if(!M || !M->elements) return 2;
	return 0;
}

void FreeStr(TypeStr*S){
	if(!S) return;
	if(S->value){
		free(S->value);
		S->value= NULL;}
	return;
}
