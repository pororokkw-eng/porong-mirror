#include <stdio.h>

#ifndef PORONG_STRING_H
#include "Porong/string/string.h"
#endif

int main(int argc, char**argv){
	if(argc<2) return 1;
	TypeStr S= Str(argv[1]);
	TypeMat M= Mat(1,1);
	Str2Mat(&M, &S);
	PrintMat(&M);
	FreeStr(&S);
	FreeMat(&M);
	return 0;
}
