#ifndef PORONG_STATE_H
#define PORONG_STATE_H

#include <stddef.h>
#include <stdint.h>

typedef struct PORONG_TYPE_STATE State;
typedef struct PORONG_TYPE_STATE_PRIVATE StatePrivate;
typedef struct PORONG_TYPE_STATE_VTABLE StateVtable;

struct PORONG_TYPE_STATE{
	StatePrivate*private;
	StateVtable*vtable;
	void(*destroy)(State*this);
};
struct PORONG_TYPE_STATE_VTABLE{
	size_t(*size)(State*this);
	double(*get)(State*this, intptr_t key);
	int(*set)(State*this, intptr_t key, double value);
	int(*clear)(State*this);
	int(*ls)(State*this);
};

State newState(void);

#endif