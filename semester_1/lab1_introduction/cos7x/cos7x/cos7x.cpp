#include <iostream>
#include <cmath>

int main() {
    int n = 8;
    double eps = std::pow(10, -n);
    double x;

    double res = 0.0;
    double a_n = 1.0; //текущий член ряда, стартует с нулевого (равного 1)
    int k = 1; //номер следующего члена, который будем вычислять
    std::cout << "введите x \n";
    std::cin >> x;
    double z = 7 * x;

    while (std::fabs(a_n) >= eps) {
        res += a_n;
        a_n = -a_n * (z * z) / ((2 * k - 1) * (2 * k));
        k++;
    }
    std::cout << "my cos " << res << "\n";
    std::cout << "stdcos " << std::cos(7 * x) << " \n";

    return 0;
}