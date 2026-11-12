#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <chrono>
#include <ctime>
#include <iomanip>
#include<stdexcept>

std::time_t Now() {
	auto now = std::chrono::system_clock::now();
	return std::chrono::system_clock::to_time_t(now);
}
auto FormatTime(time_t time, bool is_utc_format) {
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
void WriteLog(const std::string& msg) {
	std::ofstream log{ "log.txt", std::ios::app };
	if (log.is_open()) {
		log << FormatTime(Now(), false) << " | " << msg << '\n';
	}
}
bool isEmptyFile(std::ifstream& fin) {
	return fin.peek() == EOF;
}
std::vector<std::string> ReadFromFiles(const std::string& filename) {
	WriteLog("opening file \"" + filename +"\"");
	std::ifstream fin{ filename };
	if (!fin.is_open()) {
		WriteLog("Error: file \"" + filename + "\" could not open");
		throw "Error: file \"" + filename + "\" could not open";
	}
	WriteLog("file \"" + filename + "\" has been opened successfully");
	if (isEmptyFile(fin)){
		WriteLog("Error: file \"" + filename + "\" is empty");
		throw "Error: file \"" + filename + "\" is empty";
	}
	WriteLog("reading lines from \"" + filename + "\"");
	std::vector<std::string> lines;
	std::string line;
	while (std::getline(fin, line)) {
		lines.push_back(line);
		WriteLog("got line: \"" + line + "\"");
	}
	return lines;
}
void StringToWordsArr(const std::string& line, const std::string& delimiter, std::vector<std::string>& container) {
	size_t begin = line.find_first_not_of(delimiter, 0);
	size_t end = line.find_first_of(delimiter, begin);

	while (end != std::string::npos) {
		if (end != begin) {
			container.push_back((line.substr(begin, end - begin)));
		}
		begin = line.find_first_not_of(delimiter, end);
		end = line.find_first_of(delimiter, begin);
	}
	if (begin < line.size()) {
		container.push_back(line.substr(begin));
	}
}
void SortAscending(std::vector<std::string>& container) {
	WriteLog("sort the words in ascending order");
	std::sort(container.begin(), container.end(), [](std::string a, std::string b) {
		if (a.size() == b.size()) {
			return a < b;
		}
		return a.size() < b.size();
		});
	
}
void SortDescending(std::vector<std::string>& container) {
	WriteLog("we sort the words in descending order");
	std::sort(container.begin(), container.end(), [](std::string a, std::string b) {
		if (a.size() == b.size()) {
			return a > b;
		}
		return a.size() > b.size();
		});
}
std::string ArrToString(const std::vector<std::string>& container) {
	std::string result = "";
	for (size_t i = 0; i < container.size(); i++) {
		result += container[i];
		if (i + 1 < container.size()) {
			result += " ";
		}
	}
	return result;
}
void WriteResultToFile(const std::string& filename, const std::vector<std::string>& result) {
	WriteLog("opening file \"" + filename + "\"");
	std::ofstream fout{ filename };
	if (!fout.is_open()) {
		WriteLog("Error: \"" + filename + "\" could not open");
		throw "Error: \"" + filename + "\" could not open";
	}
	WriteLog("file \"" + filename + "\" has been opened successfully");
	WriteLog("writing result to \"" + filename + "\"");
	for (auto& line : result){
		fout << line << std::endl;
    }
	fout.close();
}
int main() {
	std::string delimiter;
	std::string answer_str;

	std::ofstream clearLog("log.txt", std::ios::trunc);
	clearLog.close();
	
	std::cout << "Введите какие символы будут являться разделителем: ";
	getline(std::cin, delimiter);

	std::cout << "Как сортировать? По возрастанию = 1, по убыванию = 2" << std::endl;
	std::getline(std::cin, answer_str);
	if (answer_str != "1" && answer_str != "2") {
		WriteLog("error: wrong choice");
		std::cout << "Нет такого варианта";
		WriteLog("program has ended with code 1");
		return 0;
	}
	int answer = std::stoi(answer_str);

	const std::string input_filename = "input.txt";
	const std::string output_filename = "output.txt";

	try {
		std::vector<std::string> result;
		std::vector<std::string> lines = ReadFromFiles(input_filename);
		for (auto& line : lines) {
			std::vector<std::string> container;
			StringToWordsArr(line, delimiter, container);

			if (!container.empty()) {
				if (answer == 1) {
					SortAscending(container);
				}
				else if (answer == 2) {
					SortDescending(container);
				}
				std::string sorted_line = ArrToString(container);
				result.push_back(sorted_line);
				WriteLog("found line \"" + sorted_line + "\"");
			}
			else {
				WriteLog("found line \"\"");
				result.push_back("");
			}
		}
		WriteResultToFile(output_filename, result);
		WriteLog("program has ended with code 0");
		std::cout << "Result has been successfully written to \"" << output_filename << "\"" << std::endl;
	} catch (const std::string& msg) {
		std::cout << msg << std::endl;
		WriteLog("program has ended with code 1");
	}catch (const char* msg) {
		std::cout << msg << std::endl;
		WriteLog("program has ended with code 1");
		}

	return 0;
}