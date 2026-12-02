#include <iostream>
#include <vector>
#include <algorithm>
#include <cctype>



int main() {

	std::vector<char> sumLine{};
	char c;

	while (std::cin.get(c)) {
		if (c == '\n') break;
		if (c == ' ') continue;
		if (!std::isdigit(c) && (c != '+' && c != '-' && c != '*' && c != '/')) continue;

		sumLine.push_back(c);
	};

	std::vector<char> ops{};
	std::vector<double> numbers{};
	for (auto iter = sumLine.begin(); iter < sumLine.end(); ++iter) {
		if (*iter == '*' || *iter == '/' || *iter == '-' || *iter == '+') {
			ops.push_back(*iter);
		}
		else {
			int number{ 0 };
			std::vector<double> digits;

			while (*iter != '*' && *iter != '/' && *iter != '-' && *iter != '+') {
				int num{ 0 };
				num = *iter - '0';

				digits.push_back(num);

				++iter;
				if (iter == sumLine.end()) break;

				if (*iter == '*' || *iter == '/' || *iter == '-' || *iter == '+') {
					ops.push_back(*iter);
					break;
				}
			}

			for (int d : digits) {
				number = number * 10 + d;
			}

			numbers.push_back(number);
		}
		if (iter == sumLine.end()) break;
	}

	for (int i = 0; i < ops.size(); ++i) {
		if (ops[i] == '*') {
			double num1{ 0 };
			double num2{ 0 };

			num1 = numbers.at(i);
			num2 = numbers.at(i + 1);

			double sum = num1 * num2;
			std::cout << num1 << "*" << num2 << "=" << sum << std::endl;
			numbers.erase(numbers.begin() + (i + 1));
			numbers.erase(numbers.begin() + (i));
			ops.erase(ops.begin() + (i));
			numbers.insert(numbers.begin() + (i), sum);
			--i;
		}
		else if (ops[i] == '/') {
			double num1{ 0 };
			double num2{ 0 };

			num1 = numbers.at(i);
			num2 = numbers.at(i + 1);

			double sum{ 0 };
			if (num1 > 0 && num2 > 0) sum = num1 / num2;

			std::cout << num1 << "/" << num2 << "=" << sum << std::endl;
			std::cout << "Cannot devide by 0" << std::endl;

			numbers.erase(numbers.begin() + (i + 1));
			numbers.erase(numbers.begin() + (i));
			ops.erase(ops.begin() + (i));
			numbers.insert(numbers.begin() + (i), sum);
			--i;
		}
	}

	for (int i = 0; i < ops.size(); ++i) {
		if (ops[i] == '+') {
			double num1{ 0 };
			double num2{ 0 };

			num1 = numbers.at(i);
			num2 = numbers.at(i + 1);

			double sum = num1 + num2;
			std::cout << num1 << "+" << num2 << "=" << sum << std::endl;
			numbers.erase(numbers.begin() + (i + 1));
			numbers.erase(numbers.begin() + (i));
			ops.erase(ops.begin() + (i));
			numbers.insert(numbers.begin() + (i), sum);
			--i;
		}
		else if (ops[i] == '-') {
			double num1{ 0 };
			double num2{ 0 };

			num1 = numbers.at(i);
			num2 = numbers.at(i + 1);

			double sum = num1 - num2;
			std::cout << num1 << "-" << num2 << "=" << sum << std::endl;
			numbers.erase(numbers.begin() + (i + 1));
			numbers.erase(numbers.begin() + (i));
			ops.erase(ops.begin() + (i));
			numbers.insert(numbers.begin() + (i), sum);
			--i;
		}
	}

	for (auto iter = numbers.begin(); iter < numbers.end(); ++iter) {
		std::cout << *iter << std::endl;
	}
	std::cout << std::endl;
	for (auto iter = ops.begin(); iter < ops.end(); ++iter) {
		std::cout << *iter << std::endl;
	}
	return 0;
}