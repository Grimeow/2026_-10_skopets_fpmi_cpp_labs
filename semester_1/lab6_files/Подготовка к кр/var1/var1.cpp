#include <iostream>
#include <sstream>
#include <fstream>
#include <vector>
#include <string>
#include <cctype>
#include<algorithm>

void ReadFile(const std::string& filename, std::string& delimiters, std::vector<std::string>& lines) {
	std::ifstream fin{filename};
	if (!fin.is_open())
		throw "File \"" + filename + "\" can not be open";

	if (!std::getline(fin, delimiters))
		throw "File \"" + filename + "\"is empty";

	std::string line;
	while (std::getline(fin, line)) {
		lines.push_back(line);
	}
	if (lines.empty())
		throw "Lines after delimiters are empty";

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
std::string ToLower(std::string word) {
	for (auto& c : word) {
		c = std::tolower(static_cast<unsigned char>(c));
	}
	return word;
}
bool isPalindrome(std::string word) {
	if (word.size() < 3) 
		return false;
	word = ToLower(word);
	std::string reversed = word;
	std::reverse(reversed.begin(), reversed.end());
	
	return reversed == word;
}
std::string FindMostFrequentVowel(std::string word) {
	std::string vowels = "aeiouy";
	word = ToLower(word);
	int max_count = 0;
	std::string result = "";
	for (auto c : vowels) {
		int count = static_cast<int>(std::count(word.begin(), word.end(), c));
		if (count > 0) {
			if (count > max_count) {
				max_count = count;
				result.clear();
				result += c;
			}
			else if (count == max_count) {
				result += ',';
				result += c;
			}
		}
	}
	return result;
}
void WriteInFile(const std::string& filename, const std::vector<std::string>& palindromes) {
	std::ofstream fout{ filename };
	if (!fout.is_open())
		throw "File \"" + filename + "\" can not be open";

	for (size_t i = 0; i < palindromes.size(); i++) {
		fout << palindromes[i];
		if (i + 1 < palindromes.size())
			fout << ", ";
	}
	fout << '\n';

	for (auto word : palindromes) {
		std::string vowels = FindMostFrequentVowel(word);
		if (!vowels.empty())
			fout << word << ": " << vowels << '\n';
	}

	fout.close();
}

int main() {
	const std::string input_filename = "in1.txt";
	const std::string output_filename = "out1.txt";
	std::string delimiters;
	std::vector<std::string> lines;
	std::vector<std::string> palindromes;
	try {
		ReadFile(input_filename, delimiters, lines);
		std::cout << "Файл успешно открыт" << '\n';
		for (auto& line : lines) {
			std::vector<std::string> words = SplitByDelimiters(delimiters, line);
			for (auto& word : words) {
				if (isPalindrome(word)) {
					palindromes.push_back(word);
				}
			}
		}
		WriteInFile(output_filename, palindromes);
		std::cout << "Результат успешно записан в файл" << '\n';
	}
	catch (const char* msg) {
		std::cout << msg << std::endl;
		return 1;
	}
	catch (const std::string& msg) {
		std::cout << msg << std::endl;
		return 1;
	}
	return 0;
}
