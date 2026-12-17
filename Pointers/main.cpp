#include <iostream>

void addTenByValue(int number);
void addTenByRef(int& number);
void addTenByPtr(int* number);

void findMinMax(int numbers[], int count, int& smallest, int& largest);
void findMinMax(int numbers[], int* count, int* smallest, int* largest);

int main() {

	//adresses
	int score{ 10 };
	int* scorePtr = &score;
	int& scoreRef = score;

	std::cout << "value int: " << score << std::endl;
	std::cout << "value pointer: " << *scorePtr << std::endl;
	std::cout << "value reference: " << scoreRef << std::endl;
	std::cout << std::endl;
	std::cout << "adress int: " << &score << std::endl;
	std::cout << "adress pointer: " << scorePtr << std::endl;
	std::cout << "adress pointer: " << &scorePtr << std::endl;
	std::cout << "adress reference: " << &scoreRef << std::endl;

	//changing through them
	score = *scorePtr;
	std::cout << "value int: " << score << std::endl;
	score = scoreRef;
	std::cout << "value int: " << score << std::endl;
	score = 12;
	std::cout << "value int: " << score << std::endl;

	int bonus{ 30 };
	std::cout << "value int bonus: " << bonus << std::endl;
	*scorePtr = bonus;
	std::cout << "value int: " << *scorePtr << std::endl;
	scoreRef = bonus;
	std::cout << "value int: " << scoreRef << std::endl;

	//three ways to pass
	addTenByValue(score);
	addTenByPtr(scorePtr);
	addTenByRef(scoreRef);

	std::cout << "adding 10:" << std::endl;
	std::cout << "int: " << score << std::endl;
	std::cout << "pointer: " << *scorePtr << std::endl;
	std::cout << "reference: " << scoreRef << std::endl;

	//return 2 results
	int numbers[15]{ 0,1,2,3,4,5,6,7,8,9,10,11,12,13,14 };
	int count{ 0 };
	int smallest{ 0 };	
	int largest{ 0 };

	int* largestPtr = &largest;
	int* smallestPtr = &smallest;
	int* countPtr = &count;
	
	findMinMax(numbers, countPtr, smallestPtr, largestPtr);
	std::cout << "count: " << count << " smallest: " << smallest << " largest: " << largest << std::endl;
	
	return 0;
}

void addTenByValue(int number)
{
	number = number + 10;
}

void addTenByRef(int& number)
{
	number = number + 10;
}

void addTenByPtr(int* number)
{
	number = number + 10;
}

void findMinMax(int numbers[], int count, int& smallest, int& largest)
{}

void findMinMax(int numbers[], int* count, int* smallest, int* largest)
{
	for (int i = numbers[0]; i < 15; ++i) {
		if (i < *smallest) *smallest = i;
		if (i > *largest) *largest = i;
		*count += 1;
	}
}
