#ifndef PORONG_STRING_H
#define PORONG_STRING_H

#include <stddef.h>

#ifndef PORONG_MATRIX_H
#include "Porong/matrix/matrix.h"
#endif

typedef struct PORONG_TYPE_STRING TypeStr;

struct PORONG_TYPE_STRING{
	size_t length;
	char*value;
};

TypeStr Str(const char*const string);

int ChangeStr(TypeStr*S, const char*const string);

int Str2Mat(TypeMat*M, TypeStr*S);

void FreeStr(TypeStr*S);

#endif
