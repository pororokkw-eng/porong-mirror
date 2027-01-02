#ifndef _PORONG_CODE_CMACRO_H
#define _PORONG_CODE_CMACRO_H

#include <stddef.h>
#if defined(_MSC_VER) && !defined(__clang__)
#include <stdbool.h>
#endif  /* defined(_MSC_VER) && !defined(__clang__) */

struct cmacro;
struct cmacro_def;

struct cmacro{
	size_t n_definitions;
	struct cmacro_def** definitions;
};
struct cmacro_def{
	bool defined;
	char* identifier;
	char* expansion;
};

struct cmacro init_cmacro(void);

int cmacro_define(
		struct cmacro *cmacro,
		char* identifier,
		char* expansion);
bool cmacro_defined(
		struct cmacro *cmacro,
		char* identifier);
int cmacro_undefine(
		struct cmacro *cmacro,
		char* identifier);

void destroy_cmacro(struct cmacro *cmacro);

#endif	/* _PORONG_CODE_CMACRO_H */
