#ifndef PORONG_DB_H
#define PORONG_DB_H

#include <stddef.h>

typedef struct PORONG_TYPE_DB TypeDB;
typedef struct PORONG_TYPE_DB_STATISTICS;
typedef struct PORONG_TYPE_DB_CONDITION TypeDBCondition;

struct PORONG_TYPE_DB_STATISTICS{
	double max, min;
	double range;
	double mean, median, mode;
	double variance;
	double standard_deviation;
};
struct PORONG_TYPE_DB_CONDITION{
};
struct PORONG_TYPE_DB{
};

#endif
