#include <iostream>
#include <string>
#include <cctype>
#include <vector>
#include <stdexcept>
#include <algorithm>
void findWordsAndReverse(const std::string& str, std::vector<std::string>& word) {
	std::string currentWord = "";
	if (str.empty()) 
		std::exit(0);
	for (char c : str) {
		if (std::isalnum(static_cast<unsigned char>(c))) {
			currentWord += c;
		}
		else {
			if (!currentWord.empty()) {
				word.push_back(currentWord);
				currentWord.clear();
			}
		}
	}
	if (!currentWord.empty()) {
		word.push_back(currentWord);
	}
	std::reverse(word.begin(), word.end());
}

void replace(std::string& str, std::vector<std::string>& word) {
	std::string current_Word = "";
	std::string result = "";
	int pos = 0;
	for (char c : str) {
		if (std::isalnum(static_cast<unsigned char>(c))) {
			current_Word += c;
		}
		else {
			if (!current_Word.empty()) {
				result += word[pos++];
				current_Word.clear();
			}
			result += c;
		}
	}
	if (!current_Word.empty()) {
		result += word[pos++];
	}
	str = result;
}
int main() {
	std::string str;
	std::vector<std::string> word;
	std::cout << "Введите строку: ";
	std::getline(std::cin, str);

	findWordsAndReverse(str, word);
	replace(str, word);
	std::cout << str;
}