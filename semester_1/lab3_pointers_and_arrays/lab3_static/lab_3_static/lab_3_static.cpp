#include <iostream>
#include <random>

int const MAX_SIZE = 1000;
int arr[MAX_SIZE];

int getValidLenght();
void inputArray(int arr[], int lenght);
bool isPalindrome(int num);
void findTheLongestPalindromeChain(int arr[], int lenght, int& maxLen, int& bestStartIndex);
void printTheLongestPalindrome(int arr[], int maxLen, int bestStartIndex);

void inputBounds(int &a, int &b);
void printRandomArray(int arr[], int lenght);
void randomArray(int arr[], int lenght, int a, int b);


int main()
{
	int lenght = getValidLenght();
	int maxLen = 0;
	int bestStartIndex = -1;

	inputArray(arr, lenght);
	findTheLongestPalindromeChain(arr, lenght, maxLen, bestStartIndex);
	printTheLongestPalindrome(arr, maxLen, bestStartIndex);

	int newLenght = getValidLenght();
	int a, b;
	inputBounds(a, b);
	randomArray(arr, newLenght, a, b);
	printRandomArray(arr, newLenght);
	findTheLongestPalindromeChain(arr, newLenght, maxLen, bestStartIndex);
	printTheLongestPalindrome(arr, maxLen, bestStartIndex);

	return 0;
}


int getValidLenght() {
	int lenght;
	std::cout << "Введите количество элементов массива: ";

	if (!(std::cin >> lenght)) {
		std::cout << "Вы ввели не число";
		std::exit(-1);
	}
	 else if (lenght <= 0) {
		std::cout << "Число должно быть положительным";
		std::exit(-1);
	}
	 else if (lenght > MAX_SIZE){
		std::cout << "Не хватает памяти";
		std::exit(-1);
	}
	return lenght;
}

void inputArray(int arr[], int lenght) {

	for (int i = 0; i < lenght; i++) {
		std::cout << "Введите элемент массива: ";
		
		if (!(std::cin >> arr[i])) {
			std::cout << "Вы ввели не число";
			std::exit(-1);
		}
	}

}

bool isPalindrome(int num) {
	if (num < 0) {
		return false;
	}
	int original = num;
	long reversed = 0;
	while (num > 0) {
		int ostatok = num % 10;
		reversed = ostatok + reversed * 10;
		num /= 10;
	}
	return original == reversed;
}

void findTheLongestPalindromeChain(int arr[], int lenght, int& maxLen, int& bestStartIndex) {
	maxLen = 0;
	bestStartIndex = -1;

	int startIndex = 0;
	int currentLen = 0;


	for (int i = 0; i < lenght; i++) {
		if (isPalindrome(arr[i])) {
			if (currentLen == 0) {
				startIndex = i;
			}
			currentLen++;
		}
		else {
			if (currentLen > maxLen) {
				maxLen = currentLen;
				bestStartIndex = startIndex;
			}
			currentLen = 0;
		}
	}
	if (currentLen > maxLen) {
		maxLen = currentLen;
		bestStartIndex = startIndex;
	}
}

void printTheLongestPalindrome(int arr[], int maxLen, int bestStartIndex) {
	if (bestStartIndex != -1) {
		std::cout << "Самая длинная цепочка палиндромов равна " << maxLen << std::endl;
		for (int i = bestStartIndex; i < bestStartIndex + maxLen; i++) {
			std::cout << arr[i] << " ";
		}
		std::cout << std::endl;
	}
	else {
		std::cout << "В массиве нет ни одного палиндрома\n";
	}

}

void inputBounds(int& a, int& b) {
	std::cout << "Введите границу массива a: ";
	if (!(std::cin >> a)) {
		std::cout << "Вы ввели не число";
		std::exit(-1);
	}
	std::cout << "Введите границу массива b: ";
		if (!(std::cin >> b)) {
			std::cout << "Вы ввели не число";
			std::exit(-1);
		}

	
	if (a > b) {
		int temp = a;
		a = b;
		b = temp;
	}
}
void printRandomArray(int arr[], int newLenght) {
	for (int i = 0; i < newLenght; i++) {
		std::cout << arr[i] << " ";
	}
	std::cout << std::endl;
}

void randomArray(int arr[], int newLenght, int a, int b) {
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<> dist(a, b);

	for (int i = 0; i < newLenght; i++) {
		arr[i] = dist(gen);
	}
}