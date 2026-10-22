#include "Statistics.h"

#include <math.h>

static double Mean(List*data);
static double Median(List*data);
static double Variance(List*data);
static double StandardDeviation(List*data);
static double Range(List*data);
static double Percentile(List*data, const double p);
static double IQR(List*data);
static double CV(List*data);
static double CorrelationCoefficient(List*x, List*y);

Statistics initStatistics(void){
	Statistics statistics= {
		.mean= Mean,
		.median= Median,
		.variance= Variance,
		.standardDeviation= StandardDeviation,
		.range= Range,
		.percentile= Percentile,
		.iqr= IQR,
		.cv= CV,
		.corr= CorrelationCoefficient,
	};
	return statistics;
}

static double Mean(List*data){
	if(!data) return NAN;
	size_t n= data->vtable->len(data);
	double sum= 0.0;
	for(size_t i=0; i<n; i++)
		sum+= data->vtable->get(data, i);
	return (sum/n);
}
static double Median(List*data){
	if(!data) return NAN;
	data->vtable->sort(data);
	size_t n= data->vtable->len(data);
	if(!(n%2)){
		double left= data->vtable->get(data, n/2-1);
		double right= data->vtable->get(data, n/2);
		return ((left+right)/2);
	}else{
		double mid= data->vtable->get(data, n/2);
		return mid;
	}
}
static double Variance(List*data){
	if(!data) return NAN;
	size_t n= data->vtable->len(data);
	double mean= Mean(data);
	double sum= 0.0;
	for(size_t i=0; i<n; i++){
		double x= data->vtable->get(data, i);
		sum+= (x-mean)*(x-mean);
	}
	return (sum/(n-1));
}
static double StandardDeviation(List*data){
	if(!data) return NAN;
	double variance= Variance(data);
	return sqrt(variance);
}
static double Range(List*data){
	if(!data) return NAN;
	data->vtable->sort(data);
	size_t n= data->vtable->len(data);
	double max= data->vtable->get(data, n-1);
	double min= data->vtable->get(data, 0);
	return (max-min);
}
static double Percentile(List*data, const double p){
	if(!data) return NAN;
	data->vtable->sort(data);
	size_t n= data->vtable->len(data);
	double percentile= 0.0;
	if(floor(n*p)==n*p){
		percentile= data->vtable->get(data, n*p)+data->vtable->get(data, n*p+1);
		percentile/= 2.0;
	}else{
		percentile= data->vtable->get(data, ceil(n*p));
	}
	return percentile;
}
static double IQR(List*data){
	if(!data) return NAN;
	double Q3= Percentile(data, 0.75);
	double Q1= Percentile(data, 0.25);
	return (Q3-Q1);
}
static double CV(List*data){
	if(!data) return NAN;
	double mean= Mean(data);
	double standard_deviation= StandardDeviation(data);
	return ((standard_deviation/mean)*100);
}
static double CorrelationCoefficient(List*x, List*y){
	if(!x || !y) return NAN;
	if(x->vtable->len(x) != y->vtable->len(y)) return NAN;
	size_t n= x->vtable->len(x);
	double x_mean= Mean(x);
	double y_mean= Mean(y);
	double S_xx= Variance(x)*(n-1);
	double S_yy= Variance(y)*(n-1);
	double S_xy= 0.0;
	for(size_t i=0; i<n; i++){
		double x_i= x->vtable->get(x, i);
		double y_i= y->vtable->get(y, i);
		S_xy+= (x_i - x_mean)*(y_i - y_mean);
	}
	double r= (S_xy / (sqrt(S_xx) * sqrt(S_yy)));
	return r;
}