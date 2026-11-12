#ifndef PORONG_MATRIX_H
#include "Porong/matrix.h"
#endif

#include <stdlib.h>
#include <string.h>
#include <cuda_runtime.h>

__global__ void matmul_kernel(const float*A, const float*B, float*C, int M, int K, int N, bool tA, bool tB){
	int row= blockIdx.y * blockDim.y + threadIdx.y;
	int col= blockIdx.x * blockDim.x + threadIdx.x;

	if(tA && tB){
		if(row<M && col<N){
			float sum= 0.0f;
			for(int k=0; k<K; ++k)
				sum+= A[col*K+k] * B[k*N+row];
			C[row*N+col]= sum;
		}
	}else if(tA){
		if(row<M && col<N){
			float sum= 0.0f;
			for(int k=0; k<K; ++k)
				sum+= A[col*K+k] * B[k*N+col];
			C[row*N+col]= sum;
		}
	}else if(tB){
		if(row<M && col<N){
			float sum= 0.0f;
			for(int k=0; k<K; ++k)
				sum+= A[row*K+k] * B[k*N+row];
			C[row*N+col]= sum;
		}
	}else{
		if(row<M && col<N){
			float sum= 0.0f;
			for(int k=0; k<K; ++k)
				sum+= A[row*K+k] * B[k*N+col];
			C[row*N+col]= sum;
		}
	}
}

int mulmat(mat_t*A, bool tA, mat_t*B, bool tB, mat_t*C){
	if(!A || !A->elements) return 1;
	if(!B || !B->elements) return 2;
	if(!C || !C->elements) return 3;

	int M= (int)A->rows;
	int K= (int)A->cols;
	int N= (int)B->cols;

	if(tA && tB){
		M= (int)A->cols;
		K= (int)A->rows;
		N= (int)B->rows;}
	else if(tA){
		M= (int)A->cols;
		K= (int)A->rows;}
	else if(tB){
		N= (int)B->rows;}

	size_t szA= sizeof(float)*M*K;
	size_t szB= sizeof(float)*K*N;
	size_t szC= sizeof(float)*M*N;

	float*d_A= NULL;
	float*d_B= NULL;
	float*d_C= NULL;

	if(cudaMalloc((void**)&d_A, szA) != cudaSuccess) return 20;
	if(cudaMalloc((void**)&d_B, szB) != cudaSuccess){cudaFree(d_A); return 21;}
	if(cudaMalloc((void**)&d_C, szC) != cudaSuccess){cudaFree(d_A); cudaFree(d_B); return 22;}

	cudaMemcpy(d_A, A->elements, szA, cudaMemcpyHostToDevice);
	cudaMemcpy(d_B, B->elements, szB, cudaMemcpyHostToDevice);

	dim3 blockDim(16,16);
	dim3 gridDim((N + blockDim.x - 1) / blockDim.x, (M + blockDim.y - 1) / blockDim.y);

	matmul_kernel<<<gridDim, blockDim>>>(d_A, d_B, d_C, M, K, N, tA, tB);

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

int geluforward(mat_t*A);
