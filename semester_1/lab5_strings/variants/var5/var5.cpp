#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>
#include <algorithm>
void toWords(const std::string& str, std::vector<std::string>& container) {
	std::stringstream ss(str);
	std::string word;
	while (ss >> word) {
		container.push_back(word);
	}
}
int translate(char c) {
	switch (c) {
	case 'I': return 1;
		break;
	case 'V': return 5;
		break;
	case 'X': return 10;
		break;
	case 'L': return 50;
		break;
	case 'C': return 100;
		break;
		case 'D': return 500;
		break;
	case 'M': return 1000;
		break;
	default:
		return 0;
	}
}
int value(const std::string& str) {
	int sum = 0;
	if (str.empty()) return 0;
	for (size_t c = 0; c < str.size() - 1; c++) {
		int current = translate(str[c]);
		int next = translate(str[c + 1]);
		if (current < next) {
			sum -= current;
		}
		else {
			sum += current;
		}
	}	
	sum += translate(str[str.size() - 1]);
	return sum;
}
int processContainer(std::vector<std::string>& container, std::vector<int>& new_container) {
	for (int i = 0; i < container.size(); i++) {
		new_container.push_back(value(container[i]));
	}
	int min_idx = 0;
	int max_idx = 0;
	for (int i = 0; i < new_container.size(); i++) {
		if (new_container[i] < new_container[min_idx]) {
			min_idx = i;
		}
		if (new_container[i] > new_container[max_idx]) {
			max_idx = i;
		}
	}
	std::swap(container[min_idx], container[max_idx]);

	int sum = 0;
	for (int i = 0; i < new_container.size(); i++) {
		if (new_container[i] % 2 == 0) {
			sum += new_container[i];
		}
	}
	return sum;
}
	
int main() {
	std::string str;
	std::cout << "Введите строку из римских чисел:";
	std::vector<std::string> container;
	std::vector<int> new_container;
	std::cout << "";
	std::getline(std::cin, str);
	toWords(str, container);
	int sum = processContainer(container, new_container);

	std::cout << "Сумма четных чисел:" << sum << std::endl;;
	
	for (int i = 0; i < container.size(); i++) {
		std::cout << container[i] << " ";
	}
	std::cout << std::endl;

	return 0;
}