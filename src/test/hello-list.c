#ifndef PORONG_LIST_H
#include "List.h"
#endif

int main(void){
	List list= newList();
	list.vtable->push(&list, 1.0);
	list.vtable->push(&list, 2.0);
	list.vtable->push(&list, 3.0);
	list.vtable->push(&list, 4.0);
	list.vtable->ls(&list);
	list.vtable->rm(&list, 2);
	list.vtable->ls(&list);
	list.destroy(&list);
	return 0;
}
