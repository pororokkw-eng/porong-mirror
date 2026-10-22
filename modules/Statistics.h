#ifndef PORONG_STATISTICS_H
#define PORONG_STATISTICS_H

#ifndef PORONG_LIST_H
#include "List.h"
#endif

double Mean(List*data);
double Median(List*data);
double FreqMode(List*data);

double Variance(List*data);
double StandardDeviation(List*data);
double Range(List*data);
double Percentile(List*data, double p);
double IQR(List*data);
double CV(List*data);

double CorrelationCoefficient(List*x, List*y);

#endif