#ifndef PORONG_STATISTICS_H
#define PORONG_STATISTICS_H

#ifndef PORONG_LIST_H
#include "List.h"
#endif

typedef struct PORONG_TYPE_STATISTICS Statistics;

struct PORONG_TYPE_STATISTICS{
	double(*mean)(List*data);
	double(*median)(List*data);
	double(*variance)(List*data);
	double(*standardDeviation)(List*data);
	double(*range)(List*data);
	double(*percentile)(List*data, const double p);
	double(*iqr)(List*data);
	double(*cv)(List*data);
	double(*corr)(List*x, List*y);
};

Statistics initStatistics(void);

#endif