#ifndef PORONG_VECTOR_H
#define PORONG_VECTOR_H

#ifndef PORONG_MATRIX_H
#include "Porong/matrix/matrix.h"
#endif

typedef TypeMat TypeVec;

TypeVec Vec(size_t dimen);

int ResizeVec(TypeVec*V, size_t dimen);
int SetElementVec(TypeVec*V, size_t index, double value);

int AddVec(TypeVec*U, TypeVec*V, TypeVec*W);
int SubVec(TypeVec*U, TypeVec*V, TypeVec*W);
int ScaleVec(TypeVec*U, double k, TypeVec*V);
int DotVec(TypeVec*U, TypeVec*V, TypeVec*W);

void FreeVec(TypeVec*V);

#endif
