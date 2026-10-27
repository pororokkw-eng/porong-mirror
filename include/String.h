#ifndef PORONG_STRING_H
#define PORONG_STRING_H

#include <stddef.h>

typedef struct PORONG_TYPE_STRING String;
typedef struct PORONG_TYPE_STRING_PRIVATE StringPrivate;
typedef struct PORONG_TYPE_STRING_VTABLE StringVtable;

struct PORONG_TYPE_STRING{
	StringPrivate*private;
	StringVtable*vtable;
	void(*destroy)(String*this);
};
struct PORONG_TYPE_STRING_VTABLE{
	size_t(*len)(String*this);
	char*(*get)(String*this);
	int(*set)(String*this, const char*const value);
	int(*cat)(String*this, const char*const str);
	int(*head)(String*this, const size_t count);
	int(*tail)(String*this, const size_t count);
	int(*cp)(String*this, String*dst);
	char*(*grep)(String*this, const char*const str);
	char*(*tok)(String*this, const char*const delim);
};

String newString(const char*const value);

#endif
