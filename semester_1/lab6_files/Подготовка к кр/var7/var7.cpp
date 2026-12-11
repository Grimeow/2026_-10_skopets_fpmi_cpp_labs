#include <iostream>
#include <fstream>
#include <sstream>
#include <cctype>
#include <string>
#include <vector>
#include <algorithm>
void ReadFile(const std::string& filename, long long& n, std::vector<std::string>& lines) {
	std::ifstream fin{ filename };
	if (fin.is_open())
		throw "File \"" + filename + "\" can not be opened";
	if (fin.peek() == EOF)
		throw "File \"" + filename + "\" can not be opened";
	if (!(fin >> n))
		throw "Can not read N from \"" + filename + "\"";
	fin.ignore();
	std::string line;
	while (std::getline(fin, line))
		lines.push_back(line);
	if (lines.empty())
		throw "Lines after delim are empty";
}
bool isNumber(const std::string& word) {
	if (word.empty())
		return false;
	for (auto& c : word) {
		if (!std::isdigit(static_cast<unsigned char>(c)))
			return false;
	}
	long long value = std::stoll(word);
	return value >= 10;
}
std::string Ntansform(const std::string& word) {
	long long value = std::stoll(word);
	double increased = value * 1.2;

	std::ostringstream oss;
	oss << '[' << increased << "%]";
	return oss.str();
}
std::string ProcessingLine(std::string& line) {
	std::string delimiters = " \t,!?;:()\"'";
	std::string result = "";

	for (char& c : line) {
		if (delimiters.find(c) != std::string::npos) {
			c = ' ';
		}
	}
}
void WriteToFile(const std::string& filename, const std::vector<std::string>& lines, long long total_sum, long long n) {
	std::ofstream fout{ filename };
	if (!fout.is_open())
		throw "File \"" + filename + "\" can not be opened";

	for (size_t i = 0; i < lines.size(); i++) {
		fout << lines[i];
		if (i + 1 < lines.size())
			fout << '\n';
	}

	if (total_sum > n) {
		fout << "\n[note]";
	}

	fout.close();
}
int main() {
	long long n = 0;
	long long total_sum = 0;
	std::vector<std::string> lines;
	try {
		ReadFile("IN7.TXT", n, lines);
		for (auto& line : lines) {
			line = ProcessingLine()
		}
		WriteToFile()
	}
	return 0;
}