#include "Porong/neural.h"

#include <stdlib.h>
#include <math.h>

static int cmpf(float a, float b);

static float sumf(float*x, size_t n);

float step(float x){
	if(cmpf(x, 0.0f) >=0) return 1.0f;
	return 0.0f;
}
float sign(float x){
	if(cmpf(x, 0.0f) >=0) return 1.0f;
	return -1.0f;
}
float sygm(float x){ return (1.0f / (1.0f + exp(-x))); }

float activation(float*data, float*weights, size_t n){
	if(!data || !weights) return NAN;
	float neuron= 0.0f;
	for(size_t i=0; i<n; i++) neuron+= data[i]*weights[i];
	neuron= sign(neuron);
	return neuron;
}

static int cmpf(float a, float b){
	if(fabs(a-b) < 1e-5) return 0;
	if((a-b) >= 1e-5) return 1;
	return -1;
}

static float sumf(float*x, size_t n){
	float sum= 0.0f;
	for(size_t i=0; i<n; i++)
		sum+= x[i];
	return sum;
}
