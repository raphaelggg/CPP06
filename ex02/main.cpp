#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include "Functions.hpp"

#include <ctime>
#include <cstdlib>
#include <iostream>
int main(void){
	std::srand(std::time(NULL));
	std::cout << " ==== TEST 1 ==== " << std::endl;
	{
		Base * d = generate();
		std::cout << "Pointer: ";
		identify(d);
		std::cout << "Reference: ";
		identify(*d);
		delete(d);
	}
	std::cout << " ==== TEST 2 ==== " << std::endl;
	{
		for (int i = 0; i < 10; i++){
			std::cout << "--Test--" << std::endl;			
			Base * d = generate();
			std::cout << "Pointer: ";
			identify(d);
			std::cout << "Reference: ";
			identify(*d);
			delete(d);
		}
	}
	return (0);
}