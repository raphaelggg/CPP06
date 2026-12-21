#include "Data.hpp"
#include "Serializer.hpp"

#include <iostream>
int main(void){
	Data var;

	var.i = 45;
	uintptr_t res = Serializer::serialize(&var);
	Data *d = Serializer::deserialize(res);
	std::cout << "Original address: " << &var << std::endl;
	std::cout << "Serialized value : 0x" << std::hex << res << std::dec << std::endl;
	std::cout << "Deserialized ptr : " << d << std::endl;
	if (&var == d)
		std::cout << "Success: value through deserialize ptr: " << d->i << std::endl;
	else
		std::cout << "Error: diff" << std::endl;
	return (0);
}