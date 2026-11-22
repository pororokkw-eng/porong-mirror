#ifndef PORONG_MATRIX_H
#include "Porong/matrix.h"
#endif

#include <stdlib.h>
#include <string.h>
#include <cuda_runtime.h>
#include <stdio.h>

__global__ void matmul_kernel(const float*A, const float*B, float*C, int rA, int cA, int rB, int cB, bool tA, bool tB){
	int row= blockIdx.y * blockDim.y + threadIdx.y;
	int col= blockIdx.x * blockDim.x + threadIdx.x;

	if(tA && tB){
		if(rA != cB) return;
		if(row<cA && col<rB){
			float sum= 0.0f;
			for(int k=0; k<rA; ++k)
				sum+= A[k*rA+row] * B[col*rB+k];
			C[row*rB+col]= sum;
		}
	}else if(tA){
		if(rA != rB) return;
		if(row<cA && col<cB){
			float sum= 0.0f;
			for(int k=0; k<rA; ++k)
				sum+= A[k*rA+row] * B[k*cB+col];
			C[row*cB+col]= sum;
		}
	}else if(tB){
		if(cA != cB) return;
		if(row<rA && col<rB){
			float sum= 0.0f;
			for(int k=0; k<cA; ++k)
				sum+= A[row*cA+k] * B[col*rB+k];
			C[row*rB+col]= sum;
		}
	}else{
		if(cA != rB) return;
		if(row<rA && col<cB){
			float sum= 0.0f;
			for(int k=0; k<cA; ++k)
				sum+= A[row*cA+k] * B[k*cB+col];
			C[row*cB+col]= sum;
		}
	}
}

int mulmat(mat_t*A, bool tA, mat_t*B, bool tB, mat_t*C){
	if(!A || !A->elements) return 1;
	if(!B || !B->elements) return 2;
	if(!C || !C->elements) return 3;

	int M= A->rows, N= B->cols;

	if(tA) M= A->cols;
	if(tB) N= B->rows;

	size_t szA= sizeof(float)*A->rows*A->cols;
	size_t szB= sizeof(float)*B->rows*B->cols;
	size_t szC= sizeof(float)*M*N;

	fprintf(stderr, "szA == %zu\n", szA);

	size_t free_mem, total_mem;
	cudaMemGetInfo(&free_mem, &total_mem);
	fprintf(stderr, "Free: %zu MB, Total: %zu MB\n", free_mem / 1024 / 1024, total_mem / 1024 / 1024);

	float*d_A= NULL;
	float*d_B= NULL;
	float*d_C= NULL;

	cudaError_t err;

	cudaDeviceSynchronize();
	if((err= cudaMalloc((void**)&d_A, szA)) != cudaSuccess){fprintf(stderr, "%s\n", cudaGetErrorString(err)); return 20;}
	if(cudaMalloc((void**)&d_B, szB) != cudaSuccess){cudaFree(d_A); return 21;}
	if(cudaMalloc((void**)&d_C, szC) != cudaSuccess){cudaFree(d_A); cudaFree(d_B); return 22;}

	cudaMemcpy(d_A, A->elements, szA, cudaMemcpyHostToDevice);
	cudaMemcpy(d_B, B->elements, szB, cudaMemcpyHostToDevice);

	dim3 blockDim(16,16);
	dim3 gridDim((N + blockDim.x - 1) / blockDim.x, (M + blockDim.y - 1) / blockDim.y);

	matmul_kernel<<<gridDim, blockDim>>>(d_A, d_B, d_C, A->rows, A->cols, B->rows, B->cols, tA, tB);

	if(cudaGetLastError() != cudaSuccess){
		cudaFree(d_A); cudaFree(d_B); cudaFree(d_C);
		return 25;}

	float*buf= (float*)malloc(szC);
	if(!buf){
		cudaFree(d_A); cudaFree(d_B); cudaFree(d_C);
		return 11;}

	cudaMemcpy(buf, d_C, szC, cudaMemcpyDeviceToHost);
	cudaFree(d_A); cudaFree(d_B); cudaFree(d_C);

	float*tmp= (float*)realloc(C->elements, szC);
	if(!tmp){free(buf); return 12;}
	(C->elements)= tmp;
	memcpy(C->elements, buf, szC);
	(C->rows)= M;
	(C->cols)= N;

	free(buf);
	return 0;
}
