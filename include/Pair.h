#ifndef PORONG_PAIR_H
#define PORONG_PAIR_H

#include <stddef.h>
#include "String.h"

typedef struct PORONG_TYPE_PAIR Pair;
typedef struct PORONG_TYPE_PAIR_PRIVATE PairPrivate;
typedef struct PORONG_TYPE_PAIR_VTABLE PairVtable;

struct PORONG_TYPE_PAIR{
	PairPrivate*private;
	PairVtable*vtable;
	void(*destroy)(Pair*this);
};
struct PORONG_TYPE_PAIR_VTABLE{
	char*(*getKey)(Pair*this);
	double(*getValue)(Pair*this);
	int(*set)(Pair*this, const double value);
};

Pair newPair(const char*const key, const double value);

#endif
