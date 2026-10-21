#ifndef PORONG_LIST_H
#define PORONG_LIST_H

#include <stddef.h>

typedef struct PORONG_TYPE_LIST List;
typedef struct PORONG_TYPE_LIST_PRIVATE ListPrivate;
typedef struct PORONG_TYPE_LIST_VTABLE ListVtable;

struct PORONG_TYPE_LIST{
	ListPrivate*private;
	ListVtable*vtable;
	void(*destroy)(List*this);
};
struct PORONG_TYPE_LIST_VTABLE{
	size_t(*len)(List*this);
	double(*get)(List*this, const size_t idx);
	int(*set)(List*this, const size_t idx, const double value);
	int(*push)(List*this, const double value);
	int(*rm)(List*this, const size_t idx);
	int(*clear)(List*this);
	int(*cp)(List*this, List*dst);
	int(*ls)(List*this);
	int(*sort)(List*this);
};

List newList(void);

#endif