/*В текстовом файле IN.TXT в первой строке записаны подряд символы, которые являются
* разделителями слов в тексте, записанном в следующих строках файла. В каждой строке
* найти слова, являющиеся простыми числами, и поменять местами максимальное и
* минимальное из них. Результат записать в новый текстовый файл OUT.TXT. Если в строке
* менее двух простых чисел – в выходной файл переписать эту строку, добавив в начало
* символ ‘*’. Определение типа числа оформить функцией.
*/
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include<cctype>

struct FileData {
	std::string delimiter;
	std::vector<std::string> lines;
};

FileData ReadDelimitersAndLines(const std::string& filename) {
	FileData data;
	std::ifstream fin{ filename };
	std::string line;
	if (!fin.is_open())
		throw "Error: file can't be opened";
	if (!std::getline(fin, data.delimiter)) {
		throw "Error:file is empty";
	}
	else {
		while (std::getline(fin, line)) {
			data.lines.push_back(line);
		}
	}
	return data;
}
bool isPrime(int n) {
	if (n < 2) return false;
	if ((n != 2) && (n % 2 == 0)) return false;
	for (int i = 3; i * i <= n; i += 2) {
		if (n % i == 0) return false;
	}
	return true;
}
bool isNumber(const std::string& word) {
	if (word.empty()) return false;
	for (auto c : word) {
		if (!std::isdigit(static_cast<unsigned char>(c))) {
			return false;
		}
	}
	try {
		std::stoi(word);
	}
	catch (std::out_of_range&) {
		std::cout << "out of range";
	}
	return true;
}
std::string ProcessingLine(const std::string& line, const std::string& delimiter) {

}
void WriteResult(const std::string& filename) {
	std::ofstream fout{ filename };

	fout.close();
}
int main() {
	const std::string input_filename = "in.txt";
	const std::string output_filename = "out.txt";

	try {
		FileData data = ReadDelimitersAndLines(input_filename);
	}
	catch (const char* msg) {
		std::cout << msg << std::endl;
	}
	try {
		WriteResult(output_filename);
	}
	catch (const char* msg) {
		std::cout << msg << std::endl;
	}
}