#ifndef PORONG_MATRIX_HPP
#include "Porong/matrix/matrix.hpp"
#endif

int main(void){
	Porong::Mat A(2,3);
	Porong::Mat B(3,4);

	A= {{1,2,3}, {4,5,6}};
	B= {{1,2,3,4}, {5,6,7,8}, {9,10,11,12}};

	Porong::Mat C= A*B;

	std::cout <<C;

	return 0;
}
