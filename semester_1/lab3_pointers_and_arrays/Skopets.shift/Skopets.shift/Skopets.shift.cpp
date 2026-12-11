#include <iostream>

int inputK();
void shift(int* arr, int k, int size);
void output(int* arr, int size);


int main() {
	int size = 6;
	int arr[6] = { 1, 3, 5, 7, 23, 18 };
	int k = inputK();
	if (k < 0) {
		return 0;
	}
	shift(arr, k, 6);
	output(arr, 6);

	return 0;
}

int inputK() {
	int k;

	std::cout << "Введите, на сколько позиций вправо сдвигать массив: ";

	if (!(std::cin >> k)) {
		std::cout << "Введено не число";
		return -1;
	}
	else if (k < 0) {
			std::cout << "Сдвиг влево!";
			return -2;
	}
	return k;
}
void shift(int* arr, int k, int size) {
	k = k % size;
	for (int i = 0; i < k; i++) {
		int lastElement = arr[size - 1];
		for (int j = size - 1; j > 0; j--) {
			arr[j] = arr[j - 1];
		}
		arr[0] = lastElement;
	}

}
void output(int* arr, int size) {
	for (int i = 0; i < size; i++) {
		std::cout << arr[i] << " ";
	}
}