#ifndef PORONG_OBJECT_H
#include "Porong/Object.h"
#endif

#include <stdio.h>

int main(void){
	Init();
	ObjectT*Obj001= Int("a", 3);
	ObjectT*Obj002= Real("b", 4.0);
	ObjectT*Obj003= Str("c", "Hello!");
	Obj001->type->print("", Obj001);
	Obj002->type->print("", Obj002);
	Obj003->type->print("", Obj003);
	DestroyObject(Obj001);
	DestroyObject(Obj002);
	DestroyObject(Obj003);
	return 0;
}
