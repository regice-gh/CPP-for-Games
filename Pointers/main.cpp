#include <iostream>

int main() {
	//int y = 3;
	//int* x = &y;

	//std::cout << *x << std::endl;

	//*x = 5;

	//std::cout << *x << std::endl;

	//adresses
	int a{ 0 };
	int* b = &a;
	int& c = a;

	std::cout << "value int: " << a << std::endl;
	std::cout << "value pointer: " << *b << std::endl;
	std::cout << "value reference: " << c << std::endl;
	std::cout << std::endl;
	std::cout << "adress int: " << &a << std::endl;
	std::cout << "adress pointer: " << b << std::endl;
	std::cout << "adress pointer: " << &b << std::endl;
	std::cout << "adress reference: " << &c << std::endl;

	return 0;
}