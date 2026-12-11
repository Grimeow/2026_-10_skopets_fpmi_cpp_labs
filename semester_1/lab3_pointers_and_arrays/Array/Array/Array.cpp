#include <iostream>;

int inputK(int* arr, int size);
void shift(int* arr, int k, int size);
void output(int* arr, int size);


int main() {
	int size = 6;
	int arr[6] = { 1, 3, 5, 7, 23, 18 };
	int k = inputK(arr, 6);
	shift(arr, k, 6);
	output(arr, 6);

	return 0;
}

int inputK(int* arr, int size) {
	int k;

	std::cout << "Введите, на сколько позиций вправо сдвигать массив: ";

	if (!(std::cin >> k)) {
		std::cout << "Error";
		return 1;
	}
	return k;
}
void shift(int* arr, int k, int size) {
	k = k % size;
	for (int i = 0; i < k; i++) {
		int temp = arr[size - 1];
		for (int j = size - 1; j > 0; j--) {
			arr[j] = arr[j - 1];
		}
		arr[0] = temp;
	}

}
void output(int* arr, int size) {
	for (int i = 0; i < size; i++) {
		std::cout << arr[i] << " ";
	}
}