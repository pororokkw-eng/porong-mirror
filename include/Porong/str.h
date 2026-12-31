#ifndef PORONG_STR_H
#define PORONG_STR_H

#include <stddef.h>

struct str;

struct str{
	size_t len, cap;
	char*  value;
};

#endif
