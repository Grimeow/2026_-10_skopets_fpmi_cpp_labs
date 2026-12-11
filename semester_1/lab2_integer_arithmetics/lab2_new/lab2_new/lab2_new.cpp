#include <iostream>

#include "Header.h"


int main() {
	int n;
	int sum = 0;

	std::cout << "Введите положительное число: ";


	if (TryRead(n) != 2) {
		return 0;
	}

	sum = func(n);

	
	if (n == sum) {
		std::cout << "Число совершенно" << std::endl;
	}
	else {
		std::cout << "Число не совершенно" << std::endl;
	}

	return 0;
}

