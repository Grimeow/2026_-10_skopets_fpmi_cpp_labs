#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>
#include <algorithm>
void ReadFile(const std::string& filename, std::string& shifr, std::vector<std::string>& lines) {
	std::ifstream fin{ filename };
	if (!fin.is_open())
		throw "File\"" + filename + "\" can not be opened";
	if(!std::getline(fin, shifr))
		throw "File\"" + filename + "\" is empty";
	if (shifr.size() < 2)
		throw "Cipher in \"" + filename + "\" is too short";
	std::string line;
	while (std::getline(fin, line))
		lines.push_back(line);
}
std::vector<std::string> SplitByDelimeters(std::string& line) {
	std::string delimiters = " .,!?";
	for (auto& c : line) {
		if (delimiters.find(c) != std::string::npos)
			c = ' ';
	}
	std::vector<std::string> words;
	std::string word;
	std::stringstream ss(line);
	while (ss >> word)
		words.push_back(word);

	return words;
}
std::string ToLower(std::string word) {
	for (char& c : word) {
		c = std::tolower(static_cast<unsigned char>(c));
	}
	return word;
}
bool IsIzogramma(std::string word) {
	if (word.empty())
		return false;
	if (word.size() < 5)
		return false;
	word = ToLower(word);
	int count = 0;
	for (size_t i = 0; i < word.size(); i++) {
		for (size_t j = 0; j < i; j++) {
			if (word[j] == word[i])
				return false;
		}
	}
	return true;
}
std::string Encription(const std::string& shifr, std::string& word) {
	word = ToLower(word);
	std::string vowels = "aeiouy";
	for (char& c : word) {
		if (vowels.find(c) != std::string::npos)
			c = shifr[0];
		else if (std::isalpha(static_cast<unsigned char>(c)))
			c = shifr[1];
	}
	return word;
}
int CountOfIzograms(const std::vector<std::string> container) {
	int count = 0;
	for (size_t i = 0; i < container.size(); i++) {
		count++;
	}
	return count;
}
bool SortByLength(const std::string& a, const std::string& b) {
	return a.size() < b.size();
}
std::string TheSmallestIzogramma(std::vector<std::string> container) {
	if (container.empty())
		return "";
	std::sort(container.begin(), container.end(), SortByLength);
	return container[0];
}
void WriteToFile(const std::string& filename, const std::vector<std::string>& cipher, const std::vector<std::string> container) {
	std::ofstream fout{ filename };
	if (!fout.is_open())
		throw  "File\"" + filename + "\" can not be opened";
	for (size_t i = 0; i < cipher.size(); i++) {
		fout << cipher[i];
		if (i + 1 < cipher.size())
			fout << " ";
	}
	fout << '\n';

	int count = CountOfIzograms(container);
	std::string smallest_word = TheSmallestIzogramma(container);
	fout << count << '\n';
	fout << smallest_word;

	fout.close();
}
int main() {
	std::string shifr;
	std::vector<std::string> lines;
	std::vector<std::string> container;
	std::vector<std::string> cipher;
	try {
		ReadFile("IN6.TXT", shifr, lines);
		std::cout << "Файл успешно прочитан" << '\n';
		for (auto& line : lines) {
			std::vector<std::string> words = SplitByDelimeters(line);
			for (auto& word : words) {
				if (IsIzogramma(word)) {
					container.push_back(word);
					word = Encription(shifr, word);
					cipher.push_back(word);
				}
			}
		}
		WriteToFile("OUT6.TXT", cipher, container);
		std::cout << "Результаты успешно записаны в файл" << '\n';
	}
	catch (const char* msg) {
		std::cout << msg << '\n';
	}
	catch (const std::string& msg) {
		std::cout << msg << '\n';
	}
	return 0;
}