#ifndef PORONG_DICT_H
#define PORONG_DICT_H

#include <stdint.h>

typedef struct PORONG_TYPE_DICT Dict;

struct PORONG_TYPE_DICT{
	intptr_t key;
	double value;
};

#endif