#include <iostream>
#include <string>
#include <cctype>
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <unordered_set>

void toContainer(const std::string& str, std::vector<std::string>& container) {
	std::string word = "";
	if (str.empty()) {
		return;
	}
	for (char c : str) {
		if (std::isalnum(static_cast<unsigned char>(c))) {
			word += c;
		}
		else {
			if (!word.empty()) {
				container.push_back(word);
				word.clear();
			}
		}
	}
	if (!word.empty()) {
		container.push_back(word);
	}

}
std::string toLower(const std::string& str) {
	std::string toLowerStr = str;
	std::transform(toLowerStr.begin(), toLowerStr.end(), toLowerStr.begin(), [](char c) {
		return static_cast<unsigned char>(std::tolower(static_cast<unsigned char>(c)));
			});
	return toLowerStr;
}
std::vector<std::string> removeDuplicates(std::vector<std::string>& container) {
	std::unordered_set<std::string> seen;
	std::vector<std::string> result;
	for (auto& word : container) {
		std::string key = toLower(word);
		if (seen.insert(key).second) {
			result.push_back(word);
		}
	}
	return result;
}
int main() {
	std::string str;
	std::cout << "Введите строку ";
	std::getline(std::cin, str);
	std::vector<std::string> container;
	toContainer(str, container);
	std::vector<std::string> new_container = removeDuplicates(container);

	for (const auto& word : new_container) {
		std::cout << word << " ";
	}
	std::cout << std::endl;

	return 0;
}