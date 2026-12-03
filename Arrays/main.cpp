#include <iostream>

int main() {

	int arr[10]{};

	for (int i = 0; i < std::size(arr); ++i) {
		std::cout << "value " << i << " = " << arr[i] << std::endl;
	}

	int* parr = new int[10];
	memset(parr, 0, sizeof(int) * 10);

	for (int i = 0; i < 10; ++i) {
		std::cout << "value p " << i << " = " << parr[i] << std::endl;
	}

	int values2d[][3]{
		{ 0,1,2 },
		{ 3,4,5 },
		{ 6,7,8 },
		{ 9,10,11 }
	};

	for (int i = 0; i < 4; ++i) {
		for (int j = 0; j < 3; ++j) {
			int idx = i * 3 + j;
			std::cout << "value[" << i << "][" << j << "] is " << idx << std::endl;
		}
	}

	int* parr2d = &values2d[0][0];

	for (int i = 0; i < 12; ++i) {
		std::cout << "index: " << i << " value " << parr2d[i] << std::endl;
	}

	delete[] parr;

	return 0;
}