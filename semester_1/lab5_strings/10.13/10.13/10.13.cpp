#include <iostream>
#include "Header.h"

int main() {
    Point2D p;
    p.x = 1;
    p.y = 2;
    Triangle t{ Point2D{0, 0}, Point2D{5,0}, Point2D{0, 5} };
    if (isPointInTriangle(t, p)) {
        std::cout << "Лежит";
    }
    else {
        std::cout << "Не лежит";
    }
    return 0;
}

