#include <cuda_runtime.h>
#include <stdio.h>

#ifndef PORONG_TYPE_

__global__ void helloKernel(void){
	printf("Hello from GPU thread %d!\n", threadIdx.x);
}

__global__ int MulMat(TypeMat*C, TypeMat*A, TypeMat*B){
}

extern "C" void launch_helloKernel(void){
	helloKernel<<<1, 4>>>();
	cudaDeviceSynchronize();
}

#endif
