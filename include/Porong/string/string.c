#include "Porong/string/string.h"

#include <string.h>
#include <stdlib.h>

TypeStr Str(const char*const string){
	TypeStr S= {
		.length= 0,
		.value= malloc(1)};
	if(string) ChangeStr(&S, string);
	return S;
}

int ChangeStr(TypeStr*S, const char*const string){
	if(!S || !S->value) return 1;
	char*tmpV= realloc(S->value, strlen(string)+1);
	if(!tmpV) return 11;
	S->value= tmpV;
	memcpy(S->value, string, strlen(string));
	*(S->value +strlen(string))= 0;
	S->length= strlen(string);
	return 0;
}

int Str2Mat(TypeMat*M, TypeStr*S){
	if(!S || !S->value) return 1;
	if(!M || !M->elements) return 2;
	double*tmpM= realloc(M->elements, sizeof(double)*((S->length)+2));
	if(!tmpM) return 11;
	M->elements= tmpM; M->cols= S->length+1; M->rows= 1;
	SetElementMat(M, 0,0, 1.0);
	for(size_t i=0;i<(S->length);i++)
		SetElementMat(M, 0,i+1, *(S->value +i));
	SetElementMat(M, 0,(S->length), 0.0);
	return 0;
}

void FreeStr(TypeStr*S){
	if(!S) return;
	if(S->value){
		free(S->value);
		S->value= NULL;}
	return;
}
