#include "Statistics.h"

#include <math.h>

double Mean(List*data){
	if(!data) return NAN;
	size_t n= data->vtable->len(data);
	double sum= 0.0;
	for(size_t i=0; i<n; i++)
		sum+= data->vtable->get(data, i);
	return (sum/n);
}
double Median(List*data){
	if(!data) return NAN;
	return 0.0;
}
double FreqMode(List*data){
	if(!data) return NAN;
	return 0.0;
}

double Variance(List*data){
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
double StandardDeviation(List*data){
	if(!data) return NAN;
	double variance= Variance(data);
	return sqrt(variance);
}
double Range(List*data){
	if(!data) return NAN;
	data->vtable->sort(data);
	size_t n= data->vtable->len(data);
	double max= data->vtable->get(data, n-1);
	double min= data->vtable->get(data, 0);
	return (max-min);
}
double Percentile(List*data, double p){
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
double IQR(List*data){
	if(!data) return NAN;
	double Q3= Percentile(data, 0.75);
	double Q1= Percentile(data, 0.25);
	return (Q3-Q1);
}
double CV(List*data){
	if(!data) return NAN;
	double mean= Mean(data);
	double standard_deviation= StandardDeviation(data);
	return ((standard_deviation/mean)*100);
}