#ifndef PORONG_NUMBER_HPP
#include "Porong/number/set.hpp"
#endif

int main(void){
	Porong::Set A(3,2,1);
	A.add(1.0);
	A.add({1,2,3,4,5});
	std::cout <<A;
	std::cout <<A.size() <<"\n";
	return 0;
}
