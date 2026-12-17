#include <algorithm>
#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
std::time_t Now() {
	auto now = std::chrono::system_clock::now();
	return std::chrono::system_clock::to_time_t(now);
}
auto FormatTime(std::time_t time, bool is_utc_format) {
#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable: 4996)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#endif

	return is_utc_format
		? std::put_time(std::gmtime(&time), "%x %X")
		: std::put_time(std::localtime(&time), "%x %X");

#if defined(_MSC_VER)
#pragma warning(pop)
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
}
void WriteLog(std::ostream& log, const std::string& msg) {
	log << FormatTime(Now(), false) << " | " << msg << '\n';
}
bool IsEmptyFile(std::ifstream& fin) {
	return fin.peek() == EOF;
}
void CheckInputFile(const std::string& input_filename, std::ifstream& fin, std::ostream& log) {
	if (!fin) {
		std::string err = "Error: file \"" + input_filename + "\" could not open";
		WriteLog(log, err);
		throw std::runtime_error(err);
	}
	WriteLog(log, "file \"" + input_filename + "\" has been opened successfully");

	if (IsEmptyFile(fin)) {
		std::string err = "Error: file \"" + input_filename + "\" is empty";
		WriteLog(log, err);
		throw std::runtime_error(err);
	}
}
void LineToWords(const std::string& line, const std::string& delimiter, std::vector<std::string>& words) {
	words.clear();
	size_t begin = line.find_first_not_of(delimiter, 0);
	while (begin != std::string::npos) {
		size_t end = line.find_first_of(delimiter, begin);
		if (end == std::string::npos) {
			words.push_back(line.substr(begin));
			break;
		}
		words.push_back(line.substr(begin, end - begin));
		begin = line.find_first_not_of(delimiter, end);
	}
}
void SortWords(std::vector<std::string>& words, bool ascending, std::ostream& log) {
	if (ascending) {
		WriteLog(log, "sort the words in ascending order");
		std::sort(words.begin(), words.end(), [](const std::string& a, const std::string& b) {
			if (a.size() == b.size()) {
				return a < b;
			}
			return a.size() < b.size();
			});
	}
	else {
		WriteLog(log, "we sort the words in descending order");
		std::sort(words.begin(), words.end(), [](const std::string& a, const std::string& b) {
			if (a.size() == b.size()) {
				return a > b;
			}
			return a.size() > b.size();
			});
	}
}
void WriteWords(std::ostream& fout, const std::vector<std::string>& words) {
	for (size_t i = 0; i < words.size(); ++i) {
		fout << words[i];
		if (i + 1 < words.size()) {
			fout << ' ';
		}
	}
	fout << '\n';
}
void ProcessFiles(std::ifstream& fin, const std::string& output_filename, const std::string& delimiter, bool ascending, std::ostream& log) {
	WriteLog(log, "opening file \"" + output_filename + "\"");
	std::ofstream fout(output_filename);
	if (!fout.is_open()) {
		std::string err = "Error: \"" + output_filename + "\" could not open";
		WriteLog(log, err);
		throw std::runtime_error(err);
	}
	WriteLog(log, "file \"" + output_filename + "\" has been opened successfully");
	WriteLog(log, "sorting lines to \"" + output_filename + "\"");

	std::string line;
	std::vector<std::string> words;

	while (std::getline(fin, line)) {
		LineToWords(line, delimiter, words);
		if (!words.empty()) {
			SortWords(words, ascending, log);
			WriteWords(fout, words);
			WriteLog(log, "processed line with " + std::to_string(words.size()) + " words");
		}
		else {
			fout << '\n';
			WriteLog(log, "processed empty line");
		}
	}
}
int main() {
	std::ofstream log("log.txt", std::ios::out | std::ios::trunc);
	if (!log.is_open()) {
		std::cout << "Не удалось открыть log.txt\n";
		return 1;
	}
	const std::string input_filename = "input.txt";
	const std::string output_filename = "output.txt";

	WriteLog(log, "opening file \"" + input_filename + "\"");
	std::ifstream fin(input_filename);
	try {
		CheckInputFile(input_filename, fin, log);
	}
	catch (const std::exception& e) {
		std::cout << e.what() << '\n';
		WriteLog(log, "program has ended with code 1");
		return 1;
	}

	std::string delimiter;
	std::cout << "Введите какие символы будут являться разделителем: ";
	if (!std::getline(std::cin, delimiter)) {
		WriteLog(log, "error: failed to read delimiter");
		WriteLog(log, "program has ended with code 1");
		return 1;
	}

	std::string answer_str;
	std::cout << "Как сортировать? По возрастанию = 1, по убыванию = 2\n";
	if (!std::getline(std::cin, answer_str) || (answer_str != "1" && answer_str != "2")) {
		WriteLog(log, "error: wrong choice");
		std::cout << "Нет такого варианта\n";
		WriteLog(log, "program has ended with code 1");
		return 1;
	}

	const bool ascending = (answer_str == "1");

	try {
		ProcessFiles(fin, output_filename, delimiter, ascending, log);
		WriteLog(log, "program has ended with code 0");
		std::cout << "Result has been successfully written to \"" << output_filename << "\"\n";
	}
	catch (const std::exception& e) {
		std::cout << e.what() << '\n';
		WriteLog(log, "program has ended with code 1");
		return 1;
	}

	return 0;
}
