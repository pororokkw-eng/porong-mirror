#ifndef PORONG_DICT_H
#define PORONG_DICT_H

#include <stdint.h>
#include "String.h"

typedef struct PORONG_TYPE_DICT Dict;
typedef struct PORONG_TYPE_DICT_PRIVATE DictPrivate;
typedef struct

struct PORONG_TYPE_DICT{
	String key;
	double value;
};

Dict newDict(const char*const key, const double value);

#endif