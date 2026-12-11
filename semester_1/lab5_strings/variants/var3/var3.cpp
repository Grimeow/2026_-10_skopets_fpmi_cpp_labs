#include <iostream>
#include <string>
#include <cctype>
#include <vector>
#include <stdexcept>
bool checkNumber(const std::string& number) {
	if (number.empty()) {
		std::cout << "Вы ничего не ввели" << std::endl;
		return false;
	}
	if (number.size() != 19) {
		std::cout << "Неверное количество символов" << std::endl;
		return false;
	}
	if (number[0] != '+' || number[4] != ' ' || number[5] != '(' || number[8] != ')' 
		|| number[9] != ' ' || number[13] != '-' || number[16] != '-') {
		std::cout << "Неверный синтаксис" << std::endl;
		return false;
	}

	if (number.substr(1, 3) != "375") {
		std::cout << "Неверный регион" << std::endl;
		return false;
	}

	std::string code = number.substr(6, 2);
	if ( code != "25" && code != "29" && code != "33" && code != "44") {
		std::cout << "Неверный код" << std::endl;
		return false;
	}

	return true;
}

int sumOfNumbers(const std::string& number) {
	int sum = 0;
	for (auto c : number) {
		if (std::isdigit(static_cast<unsigned char>(c))) {
			int digit = (c - '0');
			if (digit % 2 == 0) {
				sum += digit;
			}
		}
	}
	return sum;
}

int main() {
	std::string number;
	std::cout << "Введите номер телефона в формате +375 (25/29/33/44) XXX-XX-XX: ";
	std::getline(std::cin, number);

	bool success = checkNumber(number);

	if (!success) {
		for (int i = 2; i < 5; i++) {
			std::cout << "Попытка номер " << i;
			std::getline(std::cin, number);
			success = checkNumber(number);
			if (success) break;
		}
	}

	if (success) {
		int sum = sumOfNumbers(number);
		std::cout << "Ваш номер: " << number << std::endl;
		std::cout << "Сумма цифр равна: " << sum << std::endl;
	}
	else {
		std::cout << "Превышено количество попыток\n";
	}
	
	
	return 0;
}