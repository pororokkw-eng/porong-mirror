#include "Vector.h"

#include <stdlib.h>
#include <math.h>

typedef struct PORONG_TYPE_VECTOR_PRIVATE VectorPrivate;

struct PORONG_TYPE_VECTOR_PRIVATE{
	size_t dimen;
	double*elements;
};

static size_t dimen(Vector*this);
static double get(Vector*this, const size_t idx);
static int assign(Vector*this, const size_t idx, const double value);
static int resize(Vector*this, const size_t dimen);
static int add(Vector*this, Vector*other, Vector*result);
static int sub(Vector*this, Vector*other, Vector*result);
static int scale(Vector*this, const double s, Vector*result);
static double dot(Vector*this, Vector*other);
static int cross(Vector*this, Vector*other, Vector*result);

static VectorVtable vtable= {
	.dimen= dimen,
	.get= get,
	.assign= assign,
	.resize= resize,
	.add= add,
	.sub= sub,
	.scale= scale,
	.dot= dot,
	.cross= cross,
};

static void destroy(Vector*this);

Vector newVector(const size_t dimen){
	Vector v= {
		.private= malloc(sizeof(VectorPrivate)),
		.vtable= &vtable,
		.destroy= destroy};
	return v;
}

static size_t dimen(Vector*this){
	if(!this || !this->private || !this->private->elements) return 0;
	return (this->private->dimen);
}
static double get(Vector*this, const size_t idx){
	if(!this || !this->private || !this->private->elements) return NAN;
	if(idx >= (this->private->dimen)) return NAN;
	return *(this->private->elements +idx);
}
static int assign(Vector*this, const size_t idx, const double value){
	if(!this || !this->private || !this->private->elements) return 1;
	if(idx >= (this->private->dimen)) return 5;
	*(this->private->elements +idx)= value;
	return 0;
}
static int resize(Vector*this, const size_t dimen){
	if(!this || !this->private || !this->private->elements) return 1;
	double*tmp= realloc(this->private->elements, sizeof(double)*dimen);
	if(!tmp) return 11;
	(this->private->elements)= tmp;
	(this->private->dimen)= dimen;
	return 0;
}
static int add(Vector*this, Vector*other, Vector*result);
static int sub(Vector*this, Vector*other, Vector*result);
static int scale(Vector*this, const double s, Vector*result);
static double dot(Vector*this, Vector*other);
static int cross(Vector*this, Vector*other, Vector*result);
