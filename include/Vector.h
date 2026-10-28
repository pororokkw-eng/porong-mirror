#ifndef PORONG_VECTOR_H
#define PORONG_VECTOR_H

#include <stddef.h>

typedef struct PORONG_TYPE_VECTOR Vector;
typedef struct PORONG_TYPE_VECTOR_PRIVATE VectorPrivate;
typedef struct PORONG_TYPE_VECTOR_VTABLE VectorVtable;

struct PORONG_TYPE_VECTOR{
	VectorPrivate*private;
	VectorVtable*vtable;
	void(*destroy)(Vector*this);
};
struct PORONG_TYPE_VECTOR_VTABLE{
	size_t(*dimen)(Vector*this);
	double(*get)(Vector*this, const size_t idx);
	int(*assign)(Vector*this, const size_t idx, const double value);
	int(*resize)(Vector*this, const size_t dimen);
	int(*add)(Vector*this, Vector*other, Vector*result);
	int(*sub)(Vector*this, Vector*other, Vector*result);
	int(*scale)(Vector*this, const double s, Vector*result);
	double(*dot)(Vector*this, Vector*other);
	int(*cross)(Vector*this, Vector*other, Vector*result);
};

Vector newVector(const size_t dimen);

#endif
