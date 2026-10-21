#include "Statistics.h"

#include <math.h>

double mean(List*data){
	if(!data) return NAN;
	size_t n= data->vtable->len(data);
	double sum= 0.0;
	for(size_t i=0; i<n; i++)
		sum+= data->vtable->get(data, i);
	return (sum/n);
}
double median(List*data){
	if(!data) return NAN;
	return 0.0;
}
double freq(List*data){
	if(!data) return NAN;
	return 0.0;
}