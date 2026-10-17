#ifndef PORONG_MATRIX_HPP
#define PORONG_MATRIX_HPP

#include <vector>
#include <cstddef>
#include <stdexcept>
#include <iostream>
#include <algorithm>

namespace Porong{
	class Mat{
		private:
			size_t rows;
			size_t cols;
			std::vector<std::vector<double>> data;
		public:
			Mat(size_t r, size_t c):
				rows(r), cols(c), data(r, std::vector<double>(c, 0.0)){}

			size_t getRows() const{return rows;}
			size_t getCols() const{return cols;}
			double getElement(size_t r, size_t c) const{
				return this->data[r][c];
			}

			void swap(Mat& M) noexcept{
				std::swap(rows, M.rows);
				std::swap(cols, M.cols);
				std::swap(data, M.data);
			}

			Mat& operator=(Mat M){
				this->swap(M);
				return *this;
			}
			Mat& operator=(const std::vector<std::vector<double>>& vec2d){
				if(vec2d.empty()){
					data.clear();
					rows= 0;
					cols= 0;
					return *this;
				}

				data= vec2d;
				rows= vec2d.size();
				cols= vec2d[0].size();
				return *this;
			}
			Mat operator+(const Mat& M) const{
				if(this->rows != M.rows || this->cols != M.cols)
					throw std::invalid_argument("ERR_LSZ_NEQ_RSZ");
				Mat result(this->rows, this->cols);
				for(size_t row=0; row<(this->rows); row++){
					for(size_t col=0; col<(this->cols); col++)
						result.data[row][col]= this->data[row][col] + M.data[row][col];
				}
				return result;
			}
			Mat operator*(const double scalar) const{
				Mat result(this->rows, this->cols);
				for(size_t row=0; row<(this->rows); row++){
					for(size_t col=0; col<(this->cols); col++)
						result.data[row][col]= this->data[row][col] * scalar;
				}
				return result;
			}
			Mat operator*(const Mat& M) const{
				if(this->cols != M.rows) throw std::invalid_argument("ERR_LCOL_NEQ_RROW");
				Mat result(this->rows, M.cols);
				for(size_t row=0; row<(this->rows); row++){
					for(size_t col=0; col<(M.cols); col++){
						for(size_t t=0; t<(this->cols); t++)
							result.data[row][col] += this->data[row][t]*M.data[t][col];
					}
				}
				return result;
			}

			friend std::ostream& operator<<(std::ostream& os, const Mat& M){
				os <<"(mat) [\n";
				for(size_t row=0; row<(M.rows); row++){
					os <<"\t[ ";
					for(size_t col=0; col<(M.cols); col++)
						os <<M.data[row][col] <<"\t";
					os <<" ]\n";
				}
				os <<"]\n";
				return os;
			}

			Mat(const Mat& other) = default;
	};
}

#endif
