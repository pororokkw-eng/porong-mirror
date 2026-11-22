#ifndef PORONG_NEURAL_H
#define PORONG_NEURAL_H

#include <stddef.h>

float step(float x);
float sign(float x);
float sygm(float x);

float activation(float*data, float*weights, size_t n);

#endif
