#include "Probability.h"

#include <math.h>

static int Facto(int n);
static double Permu(int n, int r);
static double Combi(int n, int r);
static double Prob(double event, List*space);
static double IntersectionProb(double event_A, double event_B, List*space_A, List*space_B);
static double UnionProb(double event_A, double event_B, List*space_A, List*space_B);
static double ConditionalProb(double event, double priorinfo, List*space_A, List*space_B);

Probability initProbability(void){
	Probability probability= {
		.facto= Facto,
		.permu= Permu,
		.combi= Combi,
		.prob= Prob,
		.intersectionProb= IntersectionProb,
		.unionProb= UnionProb,
		.conditionalProb= ConditionalProb,
	};
	return probability;
}

static int Facto(int n){
	if(n<=0) return 1;
	int result= 1.0;
	for(int i=2; i<n; i++) result*= i;
	return result;
}
static double Permu(int n, int r){
	if(n<r) return NAN;
	return (double)Facto(n)/Facto(n-r);
}
static double Combi(int n, int r){
	if(n<r) return NAN;
	return (double)Facto(n)/(Facto(n-r)*Facto(r));
}
static double Prob(double event, List*space){
	if(!space) return NAN;
	size_t n= space->vtable->len(space);
	size_t count= 0;
	for(size_t i=0; i<n; i++){
		double value= space->vtable->get(space, i);
		if(fabs(value-event)<=1e-5) count++;
	}
	return (double)count/n;
}
static double IntersectionProb(double event_A, double event_B, List*space_A, List*space_B){
	if(!space_A || !space_B) return NAN;
	if(space_A->vtable->len(space_A) != space_B->vtable->len(space_B)) return NAN;
	size_t n= space_A->vtable->len(space_A);
	size_t count= 0;
	for(size_t i=0; i<n; i++){
		double a= space_A->vtable->get(space_A, i);
		double b= space_B->vtable->get(space_B, i);
		if(fabs(a-event_A)<=1e-5 && fabs(b-event_B)<=1e-5) count++;
	}
	return (double)count/n;
}
static double UnionProb(double event_A, double event_B, List*space_A, List*space_B){
	if(!space_A || !space_B) return NAN;
	return (Prob(event_A, space_A)+Prob(event_B, space_B)-IntersectionProb(event_A, event_B, space_A, space_B));
}
static double ConditionalProb(double event, double priorinfo, List*space_A, List*space_B){
	if(!space_A || !space_B) return NAN;
	double P_B= Prob(priorinfo, space_B);
	double P_AB= IntersectionProb(event, priorinfo, space_A, space_B);
	return (P_AB/P_B);
}
