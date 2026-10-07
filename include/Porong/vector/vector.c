#include "Porong/vector/vector.h"

TypeVec Vec(size_t dimen){
	TypeVec V= Mat(1, dimen);
	return V;
}

int ResizeVec(TypeVec*V, size_t dimen){
	if(!V || !V->elements) return 1;
	ResizeMat(V, 1, dimen);
	return 0;
}
int SetElementVec(TypeVec*V, size_t index, double value){
	if(!V || !V->elements) return 1;
	if(index >= V->cols) return 5;
	return SetElementMat(V, 0, index, value);
}

int AddVec(TypeVec*U, TypeVec*V, TypeVec*W){
	if(!V || !V->elements) return 1;
	if(!W || !W->elements) return 2;
	if(!U || !U->elements) return 3;
	return 0;
}
int SubVec(TypeVec*U, TypeVec*V, TypeVec*W);
int ScaleVec(TypeVec*U, double k, TypeVec*V);
int DotVec(TypeVec*U, TypeVec*V, TypeVec*W);

void FreeVec(TypeVec*V){
	if(!V) return;
	FreeMat(V);
}
