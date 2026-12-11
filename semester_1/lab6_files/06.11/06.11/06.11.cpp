#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <optional>
#include <string>
#include <vector>
#include <sstream>


double FindAvgBetweenZeros(const std::vector<int32_t>& v) {
    if (v.empty()) {
        throw "Error: array has no elements!!!";
    }

    std::optional<size_t> first_zero;
    for (size_t i = 0; i < v.size(); ++i) {
        if (v[i] == 0) {
            first_zero = i;
            break;
        }
    }

    std::optional<size_t> last_zero;
    for (size_t i = v.size(); i > 0u; --i) {
        if (v[i - 1] == 0) {
            last_zero = i - 1;
            break;
        }
    }

    if (!first_zero.has_value() || !last_zero.has_value()) {
        throw "Error: array has no no zeros!!!";
    }
    else if (first_zero.value() == last_zero.value()) {
        throw "Error: array has only one zero!!!";
    }
    else if (*first_zero + 1 == *last_zero) {
        throw "Error: no elements between zeros";
    }
    else {
        int64_t sum = std::accumulate(v.begin() + *first_zero, v.begin() + *last_zero, int64_t{});
        return static_cast<double>(sum) / (*last_zero - *first_zero - 1);
    }
}


// input.txt: 0 1 2 3 4 0 12 15
// output.txt: 2.5

bool IsEmptyFile(std::ifstream& fin) {
    // return file.peek() == EOF;
    return fin.peek() == std::ifstream::traits_type::eof();
}


std::vector<std::vector<int32_t>> ReadSequenceFromFile(const std::string& filename) {

    std::ifstream fin{ filename };

    if (!fin.is_open()) {
        throw "Error: could not open file \"" + filename + "\"!!!";
    }

    if (IsEmptyFile(fin)) { // EOF
        throw "Error: file \"" + filename + "\" is empty";
    }

    std::vector<std::vector<int32_t>> sequences;
    std::string line;
    while (std::getline(fin, line)) {
        std::stringstream ss(line);
        std::vector<int32_t> row;
        int32_t x;
        while (ss >> x)
            row.push_back(x);
        sequences.push_back(row);
    }

    return sequences;
}


void WriteAvgToFile(const std::string& filename, const std::vector<std::string>& container) {
    std::ofstream fout{ filename };

    if (!fout.is_open()) {
        throw "Error: could not open file \"" + filename + "\"!!!";
    }
    for (auto res : container) {
        fout << res << '\n';
    }
    
    fout.close();
}


int main() {

    const std::string input_filename = "input.txt";
    const std::string output_filename = "output.txt";

    try {

        std::vector<std::vector<int32_t>> sequences = ReadSequenceFromFile(input_filename);
        std::vector<std::string> container;
        for (auto& seq : sequences) {
            for (int32_t item : seq) {
                std::cout << item << ' ';
            }
            std::cout << std::endl;

            try {
                double avg = FindAvgBetweenZeros(seq);
                std::cout << "avg = " << avg << '\n';
                container.push_back(std::to_string(avg));
            }
            catch (const char* msg) {
                std::cout << msg << '\n';
                container.push_back(msg);
            }
        }
            WriteAvgToFile(output_filename, container);
            std::cout << "Result hass been successfully written to"
                << std::quoted(output_filename);
    }
    catch (const std::string& msg) {
        std::cout << msg << '\n';
    }
    return 0;
}


