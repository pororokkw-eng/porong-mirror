#ifndef PORONG_STRING_H
#include "String.h"
#endif

#include <stdio.h>

int main(void){
	String hello= newString("Hello");
	printf("%s\n", hello.vtable->get(&hello));
	hello.destroy(&hello);
	return 0;
}