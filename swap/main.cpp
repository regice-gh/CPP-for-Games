#include <iostream>

void swap(int* num1, int* num2);
void swapRef(int& num1, int& num2);

int main() {
	//pointers  
	int a{ 3 };
	int b{ 5 };

	std::cout << "value a: " << a << std::endl;
	std::cout << "value b: " << b << std::endl;

	int* c = &a;
	int* d = &b;
	swap(c, d);

	std::cout << "value a: " << a << std::endl;
	std::cout << "value b: " << b << std::endl;

	std::cout << std::endl;
	std::cout << std::endl;
	std::cout << std::endl;

	//references
	int e{ 3 };
	int f{ 5 };

	std::cout << "value e: " << e << std::endl;
	std::cout << "value f: " << f << std::endl;

	int& g = e;
	int& h = f;
	swapRef(g, h);

	std::cout << "value e: " << e << std::endl;
	std::cout << "value f: " << f << std::endl;

	return 0;
}

void swap(int* num1, int* num2) {
	int a{ *num1 };
	*num1 = *num2;
	*num2 = a;	
}

void swapRef(int& num1, int& num2) {
	int e{ num1 };
	num1 = num2;
	num2 = e;
}