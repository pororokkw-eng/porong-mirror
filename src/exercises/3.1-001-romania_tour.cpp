#include <iostream>
#include <string>

namespace Exercise{
	class Location{
		private:
			double x, y;
			std::string name;
		public:
			Location(const double x, const double y, const std::string name):
				x(x), y(y), name(name) {}
			friend std::ostream& operator<<(std::ostream& os, const Location& location){
				std::cout <<"X: " <<(location.x) <<"\tY: " <<(location.y) <<"\tNAME: \"" <<(location.name) <<"\"\n";
				return os;
			}
	};
}

int main(void){
	Exercise::Location A(1,1,"Oradea");
	std::cout <<A;
	return 0;
}
