#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>
#include <algorithm>
void ReadFile(const std::string& filename, std::string& delimiters, std::vector<std::string>& lines) {
	std::ifstream fin{ filename };
	if (!fin.is_open())
		throw "File \"" + filename + "\" can not be opened";
	if (!std::getline(fin, delimiters))
		throw "File \"" + filename + "\" is empty";
	std::string line;
	while (std::getline(fin, line))
		lines.push_back(line);
	if (lines.empty())
		throw "Lines after delims are empty";
}
std::vector<std::string> SplitByDelims(const std::string& delimiters, std::string& line) {
	for (char& c : line) {
		if (delimiters.find(c) != std::string::npos) {
			c = ' ';
		}
	}
	std::vector<std::string> words;
	std::string word;
	std::stringstream ss(line);
	while (ss >> word)
		words.push_back(word);
	return words;
}
bool IsNumber(std::string& word) {
	if (word.empty())
		return false;
	size_t start = 0;
	if (word[start] == '+')
		start = 1;
	if (start >= word.size() || word[start] == '.' || word.back() == '.')
		return false;
	size_t dot_count = 0;
	for (int i =start; i < word.size(); i++) {
		if (word[i] == '.')
			dot_count++;
		else if (!std::isdigit(static_cast<unsigned char>(word[i])))
			return false;
	}
	return dot_count == 1;
}
std::string RareNumber(std::string word) {
	size_t dot = word.find('.');
	std::string drob_part = word.substr(dot + 1);
	int min_count = 0;
	std::string rare_num = "";
	for (char d = '0'; d <= '9'; d++) {
		int count = std::count(drob_part.begin(), drob_part.end(), d);
		if (count > 0) {
			if (min_count == 0 || count < min_count) {
				min_count = count;
				rare_num.clear();
				rare_num += d;
			}
			else if (count == min_count) {
				rare_num += ",";
					rare_num += d;
			}
		}
	}
	return rare_num;
}
void WriteToFile(const std::string& filename, const std::vector<std::string>& container) {
	std::ofstream fout{ filename };
	if (!fout.is_open())
		throw "File \"" + filename + "\" can not be opened";
	for (size_t i = 0; i < container.size(); i++) {
		fout << container[i];
		if (i + 1 < container.size())
			fout << " ";
	}
	fout << '\n';
	for (auto& word : container) {
		std::string rare_num = RareNumber(word); 
		fout << word << ":" << rare_num << '\n';
	}
	fout.close();
}
int main() {
	std::string delimiters;
	std::vector<std::string> lines;
	std::vector<std::string> container;
	try {
		ReadFile("IN3.TXT", delimiters, lines);
		std::cout << "Файл успешно прочитан" << '\n';
		for (auto& line : lines) {
			std::vector<std::string> words = SplitByDelims(delimiters, line);
			for (auto& word : words) {
				if (IsNumber(word)) {
					container.push_back(word);
				}
			}
		}
		WriteToFile("OUT3.TXT", container);
		std::cout << "Результат успешно записан" << '\n';
	}
	catch (const char* msg) {
		std::cout << msg << '\n';
	}
	catch (const std::string& msg) {
		std::cout << msg << '\n';
	}
	return 0;
}