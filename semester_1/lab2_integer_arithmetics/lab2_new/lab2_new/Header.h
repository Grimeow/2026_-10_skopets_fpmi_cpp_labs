#pragma once

#include <iostream>


inline int TryRead(int& n) {

	if (!(std::cin >> n)) {
		std::cout << "Введено не число\n";
		return 1;
	}

	if (n <= 0) {
		std::cout << "Число не положительное\n";
		return 0;
	}

	return 2;
}


inline int func(int n) {
	int sum = 0;
	for (int i = 1; i < n; i++) {
		if (n % i == 0) {
			sum += i;
		}

	}
	return sum;
}