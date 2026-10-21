#ifndef PORONG_STATE_H
#include "State.h"
#endif

int main(void){
	State state0= newState();
	state0.vtable->set(&state0, "Temperature", 34.6);
	state0.vtable->set(&state0, "Relation", 50.0);
	state0.vtable->ls(&state0);
	state0.vtable->set(&state0, "Temperature", 35.6);
	state0.vtable->ls(&state0);
	state0.destroy(&state0);
	return 0;
}
