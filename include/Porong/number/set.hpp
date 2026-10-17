#ifndef PORONG_SET_HPP
#define PORONG_SET_HPP

#include <vector>
#include <cstddef>
#include <cmath>
#include <iostream>
#include <algorithm>

namespace Porong{
	class Set{
		private:
			std::vector<double> data;
		public:
			/* Constructor */
			template<typename... Args>
			Set(Args... args){
				(data.push_back(args), ...);}

			/* Getter */
			std::size_t size() const{ return data.size();}
			double element(const std::size_t index) const{
				if(index >= data.size()) return std::nan("");
				return data[index];}
			std::vector<double> elements(void) const{
				return data;}
			std::vector<double> elements(std::size_t start, std::size_t end) const{
				if(start >= end || end >= data.size()) return {};
				std::vector<double> range= {};
				for(std::size_t i=0; i<data.size(); i++)
					range.push_back(data[i]);
				return range;
			}

			/* Setter */
			Set& operator=(const std::vector<double>& vec){
				if(vec.empty()){
					data.clear();
					return *this;}
				data= vec;
				return *this;}

			/* Append/Remove */
			Set& add(const double element){
				data.push_back(element);
				std::sort(data.begin(), data.end());
				data.erase(std::unique(data.begin(), data.end()), data.end());
				return *this;}
			Set& add(const std::vector<double>& vec){
				if(vec.empty()) return *this;
				data.reserve(data.size() + vec.size());
				data.insert(data.end(), vec.begin(), vec.end());
				std::sort(data.begin(), data.end());
				data.erase(std::unique(data.begin(), data.end()), data.end());
				return *this;
			}

			/* Printer */
			friend std::ostream& operator<<(std::ostream& os, const Set& set){
				os <<"(set) { ";
				for(size_t i=0; i<(set.data.size()); i++)
					os <<(set.data[i]) <<"\t";
				os <<"}\n";
				return os;
			}

			Set(const Set& other) = default;
	};
}

#endif
