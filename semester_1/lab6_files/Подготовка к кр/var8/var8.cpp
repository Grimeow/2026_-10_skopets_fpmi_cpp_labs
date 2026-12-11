#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cctype>
void ReadFile(const std::string& filename, std::string& delimiters, std::vector<std::string>& lines) {
	std::ifstream fin{ filename };
	if (!fin.is_open())
		throw "File \"" + filename + "\" can not be opened";
	if(!std::getline(fin, delimiters))
		throw "File\"" + filename + "\" is empty";
	std::string line;
	while (std::getline(fin, line))
		lines.push_back(line);
	if (lines.empty())
		throw "Lines after delimiters are empty";
}
std::vector<std::string> SplitByDelimiters(const std::string& delimiters, std::string& line) {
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
std::string ToUpper(std::string& word) {
	for (auto& c : word) {
		c = std::toupper(static_cast<unsigned char>(c));
	}
	return word;
}
bool IsNumbers(std::string word) {
	if (word.empty())
		return false;
	word = ToUpper(word);
	for (auto& c : word) {
		if (!std::isdigit(static_cast<unsigned char>(c)) && !(c >= 'A' && c <= 'F'))
			return false;
	}
	return true;
}
char FindMaxChar(std::string word) {
	word = ToUpper(word);
	char max_char = word[0];
	for (auto& c : word) {
		if (c > max_char)
			max_char = c;
	}
	return max_char;
}
void WriteToFile(const std::string& filename, const std::vector<std::string>& container) {
	std::ofstream fout{ filename };
	if (!fout.is_open())
		throw "File\"" + filename + "\" can  not be opened";
	for (size_t i = 0; i < container.size(); i++) {
		fout << container[i];
		if (i + 1 < container.size())
			fout << " ";
	}
	fout << '\n';

	for (auto& word : container) {
		char max_char = FindMaxChar(word);
		fout << word << ":" << max_char << '\n';
	}
	fout.close();
}
int main() {
	std::string delimiters;
	std::vector<std::string> lines;
	std::vector<std::string> container;
	try {
		ReadFile("IN1.TXT", delimiters, lines);
		std::cout << "File has been readen" << std::endl;
		for (auto& line : lines) {
			std::vector<std::string> words = SplitByDelimiters(delimiters, line);
			for (auto& word : words) {
				if (IsNumbers(word))
					container.push_back(word);
			}
		}
		WriteToFile("OUT1.TXT", container);
		std::cout << "Result has been written to file";
	}
	catch (const char* msg) {
		std::cout << msg << '\n';
	}
	catch (const std::string& msg) {
		std::cout << msg << '\n';
	}
	return 0;
}