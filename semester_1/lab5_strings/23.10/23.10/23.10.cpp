/*Вволится строка и посчитывается сумма чисел в ней*/
#include <iostream>
#include <string>
#include <vector>
#include <cctype>
#include <stdexcept>

bool isNumber(const std::string word) {
	if (word.empty()) return false;

	int startIndex = 0;
	if (word[0] == '-') {
		if (word.size() == 1) {
			return false;
		}
		startIndex = 1;
	}
	for (size_t i = startIndex; i < word.size(); i++){
		if (!std::isdigit(static_cast<unsigned char>(word[i]))) {
			return false;
		}
	}
	return true;
}

int main() {
	std::string text;
	std::cout << "Введите строку: ";
	std::getline(std::cin, text);

	int sum = 0;
	std::string word = "";

	for (char c : text) {
		if (std::isalnum(static_cast<unsigned char> (c)) || c == '-') {
			word += c;
		}
		else {
			if (!word.empty()) {
				if (isNumber(word)) {
					sum += std::stoi(word);
				}
				word.clear();
			}
		}
	}
	if (!word.empty() && isNumber(word)) {
		sum += std::stoi(word);
	}

	std::cout << "Сумма чисел равна: " << sum << std::endl;

	return 0;
} 