#include "Porong/code/cmacro.h"

#include <stdio.h>

int main(void){
	struct cmacro cmacro= init_cmacro();
	bool result= false;

	result= cmacro_defined(&cmacro, "_LINUX_KERNEL_H");
	printf("r= %d\n", result);
	if(!result) cmacro_define(&cmacro, "_LINUX_KERNEL_H", "(body)");
	result= cmacro_defined(&cmacro, "_LINUX_KERNEL_H");
	printf("r= %d\n", result);

	result= cmacro_defined(&cmacro, "SIZE");
	printf("r= %d\n", result);
	if(!result) cmacro_define(&cmacro, "SIZE", "128");
	result= cmacro_defined(&cmacro, "SIZE");
	printf("r= %d\n", result);

	cmacro_undefine(&cmacro, "_LINUX_KERNEL_H");
	result= cmacro_defined(&cmacro, "_LINUX_KERNEL_H");
	printf("r= %d\n", result);

	destroy_cmacro(&cmacro);
	return 0;
}
