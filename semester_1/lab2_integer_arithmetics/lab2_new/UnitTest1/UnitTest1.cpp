#include "pch.h"
#include "CppUnitTest.h"
#include <iostream>
#include <sstream> //тестирование cin
#include <string>

#include "../lab2_new/Header.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestForPerfectNumber)
		{
			int result = func(6);
			Assert::AreEqual(6, result);
		}
		TEST_METHOD(TestForNotPerfectNumber)
		{
			int result = func(5);
			Assert::AreEqual(1, result);
		}
		TEST_METHOD(TestTryReadNegativeNumber)
		{
			std::stringstream fake_input("-5"); //виртулаьный поток данных
			auto old_cin = std::cin.rdbuf(fake_input.rdbuf()); //перенарпрявляет ввод данных на виртуальный поток

			int n = 0;
			int status = TryRead(n);
			std::cin.rdbuf(old_cin); //Возвращает настройки cin в исходное состояние
			Assert::AreEqual(0, status);
		}
		TEST_METHOD(TestTryReadPositiveNumber)
		{
			std::stringstream fake_input("10");
			auto old_cin = std::cin.rdbuf(fake_input.rdbuf());

			int n = 0;
			int status = TryRead(n);
			std::cin.rdbuf(old_cin);
			Assert::AreEqual(2, status);
			Assert::AreEqual(10, n);
		}
	};
}
