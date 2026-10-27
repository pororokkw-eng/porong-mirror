#ifndef PORONG_STRING_H
#include "String.h"
#endif

#include <stdio.h>

int main(void){
	String hello= newString("Hello");
	String pororo= newString("Pororo");
	printf("hello = %s\n", hello.vtable->get(&hello));
	printf("pororo = %s\n", pororo.vtable->get(&pororo));
	hello.vtable->set(&hello, "Hi");
	printf("hello (set) = %s\n", hello.vtable->get(&hello));
	hello.vtable->cat(&hello, " ");
	hello.vtable->cat(&hello, pororo.vtable->get(&pororo));
	printf("hello (cat) = %s\n", hello.vtable->get(&hello));
	hello.vtable->head(&hello, 5);
	printf("hello (head) = %s\n", hello.vtable->get(&hello));
	hello.vtable->tail(&hello, 2);
	printf("hello (tail) = %s\n", hello.vtable->get(&hello));
	hello.vtable->cp(&hello, &pororo);
	printf("pororo (cp) = %s\n", pororo.vtable->get(&pororo));
	hello.vtable->set(&hello, "My name is Pororo! What\'s your name?");
	printf("\'name\' (grep) = %s\n", hello.vtable->grep(&hello, "name"));
	printf("\'name\' (grep) = %s\n", hello.vtable->grep(NULL, "name"));
	hello.vtable->set(&hello, "PorongPorong Pororo LinuxMan");
	printf("hello (tok) = %s\n", hello.vtable->tok(&hello, " "));
	printf("hello (tok) = %s\n", hello.vtable->tok(NULL, " "));
	printf("hello (tok) = %s\n", hello.vtable->tok(NULL, " "));
	printf("hello (tok) = %s\n", hello.vtable->tok(NULL, " "));
	hello.destroy(&hello);
	pororo.destroy(&pororo);
	return 0;
}
