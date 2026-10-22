#ifndef PORONG_PROBABILITY_H
#define PORONG_PROBABILITY_H

#ifndef PORONG_LIST_H
#include "List.h"
#endif

double Prob(double event, List*space);
double ComplementProb(double event, List*space);
double IntersectionProb(double event_A, double event_B, List*space_A, List*space_B);
double UnionProb(double event_A, double event_B, List*space_A, List*space_B);
double ConditionalProb(double event, double priorinfo, List*space_A, List*space_B);

#endif