#include "pch.h"
#include "CppUnitTest.h"

#include "../10.13/Header.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(pointInTriangle)
		{
			Point2D a = {0, 0};
			Point2D b = {5, 0};
			Point2D c = {0, 5};
			Triangle t = { a, b, c };
			Point2D p = { 1, 2 };
			Assert::IsTrue(isPointInTriangle(t, p));
		}
		TEST_METHOD(pointNotInTriangle)
		{
			Point2D a = {0, 0};
			Point2D b = {5, 0};
			Point2D c = {0, 5};
			Triangle t = { a, b, c };
			Point2D p = { 4, 4 };

			Assert::IsFalse(isPointInTriangle(t, p));
		}
		TEST_METHOD(pointOnEdge)
		{
			Point2D a = { 0, 0 };
			Point2D b = { 6, 0 };
			Point2D c = { 0, 6 };
			Triangle t = { a, b, c };
			Point2D p = { 4, 4 };
			Point2D p_on_edge{ 3, 0 };
			Point2D p_on_hypotenuse{ 3, 3 };

			Assert::IsTrue(isPointInTriangle(t, p_on_edge));
			Assert::IsTrue(isPointInTriangle(t, p_on_hypotenuse));
		}
		TEST_METHOD(PointOnVertex)
		{
			Triangle t{ Point2D{0, 0}, Point2D{5, 0}, Point2D{0, 5} };

			Assert::IsTrue(isPointInTriangle(t, Point2D{ 0, 0 }));
			Assert::IsTrue(isPointInTriangle(t, Point2D{ 5, 0 }));
			Assert::IsTrue(isPointInTriangle(t, Point2D{ 0, 5 }));
		}
	};
}
