#ifndef PORONG_OBJECT_H
#define PORONG_OBJECT_H

#include <stddef.h>
#include <stdint.h>

typedef struct PORONG_OBJECT ObjectT;
typedef struct PORONG_TYPE TypeT;

struct PORONG_TYPE{
	ObjectT*(*add)(const char*const name, ObjectT*a, ObjectT*b);
	ObjectT*(*sub)(const char*const name, ObjectT*a, ObjectT*b);
	ObjectT*(*mul)(const char*const name, ObjectT*a, ObjectT*b);
	ObjectT*(*div)(const char*const name, ObjectT*a, ObjectT*b);
	ObjectT*(*concat)(const char*const name, ObjectT*a, ObjectT*b);
	ObjectT*(*split)(const char*const name, ObjectT*a, ObjectT*b);
	ObjectT*(*append)(const char*const name, ObjectT*l, ObjectT*o);
	ObjectT*(*remove)(const char*const name, ObjectT*l, ObjectT*o);
	ObjectT*(*print)(const char*const name, ObjectT*o);
};

struct PORONG_OBJECT{
	char*name;
	size_t refcnt;
	TypeT*type;
};

typedef struct{
	ObjectT header;
	int64_t value;
} IntT;
typedef struct{
	ObjectT header;
	double value;
} RealT;
typedef struct{
	ObjectT header;
	size_t length;
	char*value;
} StrT;
typedef struct{
	ObjectT header;
	size_t size;
	ObjectT**items;
} ListT;

int Init(void);

ObjectT* Int(const char*const name, int64_t v);
ObjectT* Real(const char*const name, double v);
ObjectT* Str(const char*const name, char* v);

void DestroyObject(ObjectT*obj);

#endif
