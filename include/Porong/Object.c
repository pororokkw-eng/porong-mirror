#include "Porong/Object.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static ObjectT* Add(const char*const name, ObjectT*a, ObjectT*b);
static ObjectT* Sub(const char*const name, ObjectT*a, ObjectT*b);
static ObjectT* Mul(const char*const name, ObjectT*a, ObjectT*b);
static ObjectT* Div(const char*const name, ObjectT*a, ObjectT*b);
static ObjectT* Concat(const char*const name, ObjectT*a, ObjectT*b);
static ObjectT* Split(const char*const name, ObjectT*a, ObjectT*b);
static ObjectT* Print(const char*const name, ObjectT*o);

static ObjectT* ToInt(ObjectT*o);
static ObjectT* ToReal(ObjectT*o);
static ObjectT* ToStr(ObjectT*o);

static const TypeT vtable= {
	.add= Add,
	.sub= Sub,
	.mul= Mul,
	.div= Div,
	.concat= Concat,
	.split= Split,
	.print= Print,
};

static TypeT typeInt= vtable;
static TypeT typeReal= vtable;
static TypeT typeStr= vtable;

int Init(void){
	memcpy(&typeInt, &vtable, sizeof(TypeT));
	memcpy(&typeReal, &vtable, sizeof(TypeT));
	return 0;
}

ObjectT* Int(const char*const name, int64_t v){
	IntT*obj= malloc(sizeof(IntT));
	obj->header.name= strdup(name);
	obj->header.refcnt= 1;
	obj->header.type= &typeInt;
	obj->value= v;
	return (ObjectT*)obj;
}
ObjectT* Real(const char*const name, double v){
	RealT*obj= malloc(sizeof(RealT));
	obj->header.name= strdup(name);
	obj->header.refcnt= 1;
	obj->header.type= &typeReal;
	obj->value= v;
	return (ObjectT*)obj;
}
ObjectT* Str(const char*const name, char* v){
	StrT*obj= malloc(sizeof(StrT));
	obj->header.name= strdup(name);
	obj->header.refcnt= 1;
	obj->header.type= &typeStr;
	obj->length= strlen(v);
	obj->value= strdup(v);
	return (ObjectT*)obj;
}

static ObjectT* Add(const char*const name, ObjectT*a, ObjectT*b){
	if(a->type == &typeInt && b->type == &typeInt){
		IntT*ia= (IntT*)a;
		IntT*ib= (IntT*)b;
		return Int(name, ia->value + ib->value);
	}
	RealT*ra= (RealT*)a;
	RealT*rb= (RealT*)b;
	return Real(name, ra->value + rb->value);
}
static ObjectT* Sub(const char*const name, ObjectT*a, ObjectT*b){
	if(a->type == &typeInt && b->type == &typeInt){
		IntT*ia= (IntT*)a;
		IntT*ib= (IntT*)b;
		return Int(name, ia->value - ib->value);
	}
	RealT*ra= (RealT*)a;
	RealT*rb= (RealT*)b;
	return Real(name, ra->value - rb->value);
}
static ObjectT* Mul(const char*const name, ObjectT*a, ObjectT*b){
	if(a->type == &typeInt && b->type == &typeInt){
		IntT*ia= (IntT*)a;
		IntT*ib= (IntT*)b;
		return Int(name, ia->value * ib->value);
	}
	RealT*ra= (RealT*)a;
	RealT*rb= (RealT*)b;
	return Real(name, ra->value * rb->value);
}
static ObjectT* Div(const char*const name, ObjectT*a, ObjectT*b){
	if(a->type == &typeInt && b->type == &typeInt){
		IntT*ia= (IntT*)a;
		IntT*ib= (IntT*)b;
		return Int(name, ia->value / ib->value);
	}
	RealT*ra= (RealT*)a;
	RealT*rb= (RealT*)b;
	return Real(name, ra->value / rb->value);
}
static ObjectT* Concat(const char*const name, ObjectT*a, ObjectT*b){
}
static ObjectT* Split(const char*const name, ObjectT*a, ObjectT*b){
}
static ObjectT* Print(const char*const name, ObjectT*o){
	if(o->type == &typeInt){
		IntT*i= (IntT*)o;
		printf("%ld\n", i->value);}
	else if(o->type == &typeReal){
		RealT*r= (RealT*)o;
		printf("%lf\n", r->value);}
	else if(o->type == &typeStr){
		StrT*s= (StrT*)o;
		printf("%s\n", s->value);}
	else return NULL;
	return NULL;
}

static ObjectT Null(void){
	ObjectT null= {
		.name= NULL,
		.refcnt= 0,
		.type= NULL,
	};
	return null;
}

void DestroyObject(ObjectT*obj){
	if(!obj) return;
	if(obj->type == &typeStr){
		StrT*s= (StrT*)obj;
		free(s->value);}
	free(obj->name);
	free(obj);
	return;
}
