#ifndef PORONG_STATE_H
#include "state.h"
#endif

int main(void){
	State state0= newState();
	state0.vtable->set(&state0, 10, 34.6);
	state0.vtable->set(&state0, 13, 50.0);
	state0.vtable->ls(&state0);
	state0.destroy(&state0);
	return 0;
}
