#ifndef PORONG_PROBABILITY_H
#define PORONG_PROBABILITY_H

#ifndef PORONG_LIST_H
#include "List.h"
#endif

typedef struct PORONG_TYPE_PROBABILITY Probability;

struct PORONG_TYPE_PROBABILITY{
	int(*facto)(int n);
	double(*permu)(int n, int r);
	double(*combi)(int n, int r);
	double(*prob)(double event, List*space);
	double(*intersectionProb)(double event_A, double event_B, List*space_A, List*space_B);
	double(*unionProb)(double event_A, double event_B, List*space_A, List*space_B);
	double(*conditionalProb)(double event, double priorinfo, List*space_A, List*space_B);
};

Probability initProbability(void);

#endif
