#include <iostream>

void checkValue(int *num, int minValue, int maxValue);

int main() {
	/*
	* Dynamic array
	*
	* Prompt size values (one value per line) and store it.
	* 
	* average
	* 
	* test
	* push
	*/
	std::cout << "Enter a number between 1 - 10: " << std::endl;

	int size{ 0 };
	std::cin >> size;

	int* num = &size;
	checkValue(num, 0, 10);

	int* arr = new int[*num];

	int maxValue{ 0 };
	int minValue{ 0 };

	for (int i = 0; i < size; ++i) {
		std::cout << "please enter value for " << (i + 1) << " of " << size << ": ";

		int value{ 0 };
		std::cin >> value;

		int* num = &value;
		checkValue(num, 0, std::numeric_limits<int>::max());

		arr[i] = value;

		if (value > maxValue) maxValue = value;
		if (value < minValue) minValue = value;
	}

	delete[] arr;

	return 0;
}

void checkValue(int* num, int minValue, int maxValue)
{
	if (*num <= minValue) std::cin.setstate(std::ios_base::failbit);
	if (*num > maxValue) std::cin.setstate(std::ios_base::failbit);

	while (std::cin.fail()) {
		std::cout << "Invalid input, only accepts numbers between " << minValue << " - " << maxValue << "!" << std::endl;
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

		std::cin >> *num;

		if (*num <= minValue) std::cin.setstate(std::ios_base::failbit);
		if (*num > maxValue) std::cin.setstate(std::ios_base::failbit);
	}
}
