#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cctype>
#include <algorithm>

void ReadFile(const std::string& filename, std::string& delimiters, std::vector<std::string>& lines) {
	std::ifstream fin{filename};
	if (!fin.is_open())
		throw "Error \"" + filename + "\" can not be open";
	if (!std::getline(fin, delimiters))
		throw "Error \"" + filename + "\" is empty";

	std::string line;
	while (std::getline(fin, line)) {
		lines.push_back(line);
	}
}
std::vector<std::string> SplitByDelimiters(const std::string& delimiters, std::string line) {
	for (auto& c : line) {
		if (delimiters.find(c) != std::string::npos)
			c = ' ';
	}
	std::stringstream ss(line);
	std::vector<std::string> words;
	std::string word;
	while (ss >> word)
		words.push_back(word);

	return words;
}
bool IsIndificator(const std::string& word) {
	if (word[0] != '_' && !std::isalpha(static_cast<unsigned char>(word[0]))) 
		return false;

	for (auto& c : word) {
		if (c != '_' && !std::isalnum(static_cast<unsigned char>(c))) {
			return false;
		}
	}
	
	return true;
}
int FindUnicSymbols(const std::string& word) {
	int uniqe = 0;
	for (size_t i = 0; i < word.size(); i++) {
		bool is_new = true;
		for (size_t j = 0; j < i; j++) {
			if (word[i] == word[j]){
				is_new = false;
				break;
			}
		}
		if (is_new)
			uniqe++;
	}
	return uniqe;
}
bool CompareCountOfUnic(const std::string& a, const std::string& b) {
	return FindUnicSymbols(a) < FindUnicSymbols(b);
}

void WriteToFile(const std::string& filename, std::vector<std::string> container) {
	std::ofstream fout{filename};
	for (size_t i = 0; i < container.size(); i++) {
		fout << container[i];
		if (i + 1 < container.size())
			fout << " ";
	}
	fout << '\n';

	std::sort(container.begin(), container.end(), CompareCountOfUnic);

	for (auto word : container) {
		int uniqe = FindUnicSymbols(word);
		
		fout << word << ":" << uniqe << '\n';
	}

	fout.close();
}
int main() {
	std::string delimiters;
	std::vector<std::string> lines;
	std::vector<std::string> container;
	try {
		ReadFile("in.txt", delimiters, lines);
		for (auto& line : lines) {
			std::vector<std::string> words = SplitByDelimiters(delimiters, line);
			for (auto& word : words) {
				if (IsIndificator(word)) {
					container.push_back(word);
				}
			}
		}
		WriteToFile("out.txt", container);
		std::cout << "Результат успешно записан";
	}
	catch (const char* msg) {
		std::cout << msg << std::endl;
	}
	catch (const std::string& msg) {
		std::cout << msg << std::endl;
	}
	return 0;
}