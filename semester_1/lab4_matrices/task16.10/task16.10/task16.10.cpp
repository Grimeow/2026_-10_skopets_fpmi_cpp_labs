#include <iostream>
#include <utility>

const int MAX = 10;
void average(int** arr, int m, int n);
float rowAverage(int** arr, int n);

int main() {
	int n, m;
	std::cout << "Enter m: ";
	if (!(std::cin >> m)) {
		std::cout << "Not a number";
		return 0;
	}
	if (m <= 0) {
		std::cout << "Must be positive";
		return 0;
	}
	std::cout << "Enter n: ";
	if (!(std::cin >> n)) {
		std::cout << "Not a number";
		return 0;
	}
	if (n <= 0) {
		std::cout << "Must be positive";
		return 0;
	}

	int** arr = new int* [m];
	for (int i = 0; i < m; i++) {
		arr[i] = new int[n];
	}

	std::cout << "Enter elements: ";
	for (int i = 0; i < m; i++) {
		for (int j = 0; j < n; j++) {
			std::cin >> arr[i][j];
		}
	}

	std::cout << "Your array: " << std::endl;
	for (int i = 0; i < m; i++) {
		for (int j = 0; j < n; j++) {
			std::cout << arr[i][j] << ' ';
		}
		std::cout << std::endl;
	}


	std::cout << "Average for rows: ";
	std::cout << std::endl;

	average(arr, m, n);

	std::cout << std::endl;

	for (int i = 0; i < m; i++) {
		delete[] arr[i];
	}
	delete[] arr;
	return 0;
}
void average(int** arr, int m, int n) {
	float* average = new float[m];
	for (int i = 0; i < m; i++) {
		float count = 0;
		for (int j = 0; j < n; j++) {
			count += arr[i][j];
		}
		average[i] = count / n;
	}


	for (int i = 0; i < m - 1; i++) {
		for (int j = 0; j < m - i - 1; j++) {
			if (average[j] > average[j + 1]) {
				std::swap(average[j], average[j + 1]);
				std::swap(arr[j], arr[j + 1]);
			}
		}
	}
	
	for (int i = 0; i < m; i++) {
		for (int j = 0; j < n; j++) {
			std::cout << arr[i][j] << " ";
		}
		std::cout << "| " << average[i];
		std::cout << std::endl;
	}
delete[] average;
}