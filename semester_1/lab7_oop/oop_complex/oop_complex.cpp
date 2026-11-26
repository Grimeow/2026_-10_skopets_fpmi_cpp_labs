#include "oop_complex.h"
#include <cmath>
#include <iostream>
#include <stdexcept>

Complex::Complex() : a(0.0), bi(0.0) {
}

Complex::Complex(double a, double bi) : a(a), bi(bi) {
}

Complex::Complex(const Complex& other) : a(other.a), bi(other.bi) {
}

Complex& Complex::operator=(const Complex& other) {
    if (this != &other) {
        a = other.a;
        bi = other.bi;
    }
    return *this;
}
bool Complex::operator==(const Complex& other) const {
    return this->a == other.a && this->bi == other.bi;
}
bool Complex::operator!=(const Complex& other) const {
    return !(*this == other);
}

Complex Complex::operator+() const {
    return *this;
}
Complex Complex::operator-() const {
    return Complex(-a, -bi);
}


Complex& Complex::operator+=(const Complex& other) {
    a += other.a;
    bi += other.bi;
    return *this;
}
Complex& Complex::operator-=(const Complex& other) {
    a -= other.a;
    bi -= other.bi;
    return *this;
}
Complex& Complex::operator*=(const Complex& other) {
    double new_a = this->a * other.a - this->bi * other.bi;
    double new_bi = this->a * other.bi + this->bi * other.a;
    a = new_a;
    bi = new_bi;
    return *this;
}
Complex& Complex::operator/=(const Complex& other) {
    double znamenatel = other.a * other.a + other.bi * other.bi;
    if (znamenatel == 0.0)
        throw std::runtime_error("Ошибка: деление на ноль");
    double new_a = (this->a * other.a + this->bi * other.bi) / znamenatel;
    double new_bi = (this->bi * other.a - this->a * other.bi) / znamenatel;
    a = new_a;
    bi = new_bi;
    return *this;
}

double Complex::Real() const {
    return a;
}
double Complex::Imag() const {
    return bi;
}
void Complex::Real(double new_a) {
    a = new_a;
}
void Complex::Imag(double new_bi) {
    bi = new_bi;
}
double Complex::Abs() const {
    return (std::hypot(a, bi));
}
Complex operator+(const Complex& left, const Complex& right) {
    return Complex(left.a + right.a, left.bi + right.bi);
}
Complex operator-(const Complex& left, const Complex& right) {
    return Complex(left.a - right.a, left.bi - right.bi);
}
Complex operator*(const Complex& left, const Complex& right) {
    return Complex(left.a * right.a - left.bi * right.bi, left.a * right.bi + left.bi * right.a);
}
Complex operator/(const Complex& left, const Complex& right) {
    double znamenatel = right.a * right.a + right.bi * right.bi;
    if (znamenatel == 0.0)
        throw std::runtime_error("Ошибка: деление на ноль");
    double new_a = (left.a * right.a + left.bi * right.bi) / znamenatel;
    double new_bi = (left.bi * right.a - left.a * right.bi) / znamenatel;
    return Complex(new_a, new_bi);
}

std::ostream& operator<<(std::ostream& os, const Complex& other) {
    os << other.a;
    if (other.bi >= 0.0) {
        os << " + " << other.bi << "i";
    } else {
        os << " - " << std::abs(other.bi) << "i";
    }
    return os;
}
std::istream& operator>>(std::istream& is, Complex& other) {
    is >> other.a >> other.bi;
    return is;
}