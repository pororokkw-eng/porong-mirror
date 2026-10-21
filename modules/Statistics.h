#ifndef PORONG_STATISTICS_H
#define PORONG_STATISTICS_H

#ifndef PORONG_LIST_H
#include "List.h"
#endif

double mean(List*data);
double median(List*data);
double freq(List*data);

#endif