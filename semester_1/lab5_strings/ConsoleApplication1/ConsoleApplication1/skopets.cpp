#include <iostream>
#include <string>
#include <algorithm>

void Shifr(const std::string& str, int& k) {
	std::string result = "";

	for (int i = 0; i < str.size(); i += k) {
		std::string substr = str.substr(i, k);
		std::reverse(substr.begin(), substr.end());
		result += substr;
	}
	if (result.size() != str.size()) {
		std::string substr = str.substr(result.size() + 1, str.size() - result.size());
		result += substr;
	}
	std::cout << result << std::endl;
}

int main() {
	int k;
	std::string str;

	if (!(std::cin >> k)) return 0;
	std::cin.ignore();
	getline(std::cin, str);

	Shifr(str, k);

	return 0;
}