#include "oop_complex.h"
#include <cmath>
#include <iostream>
#include <stdexcept>

Complex::Complex() : re_(0.0), im_(0.0) {
}

Complex::Complex(double re_, double im_) : re_(re_), im_(im_) {
}

Complex::Complex(const Complex& other) : re_(other.re_), im_(other.im_) {
}

Complex& Complex::operator=(const Complex& other) {
    if (this != &other) {
        re_ = other.re_;
        im_ = other.im_;
    }
    return *this;
}
bool Complex::operator==(const Complex& other) const {
    return this->re_ == other.re_ && this->im_ == other.im_;
}
bool Complex::operator!=(const Complex& other) const {
    return !(*this == other);
}

Complex Complex::operator+() const {
    return *this;
}
Complex Complex::operator-() const {
    return Complex(-re_, -im_);
}


Complex& Complex::operator+=(const Complex& other) {
    re_ += other.re_;
    im_ += other.im_;
    return *this;
}
Complex& Complex::operator-=(const Complex& other) {
    re_ -= other.re_;
    im_ -= other.im_;
    return *this;
}
Complex& Complex::operator*=(const Complex& other) {
    double new_re = this->re_ * other.re_ - this->im_ * other.im_;
    double new_im = this->re_ * other.im_ + this->im_ * other.re_;
    re_ = new_re;
    im_ = new_im;
    return *this;
}
Complex& Complex::operator/=(const Complex& other) {
    double znamenatel = other.re_ * other.re_ + other.im_ * other.im_;
    if (znamenatel == 0.0)
        throw std::runtime_error("Ошибка: деление на ноль");
    double new_re = (this->re_ * other.re_ + this->im_ * other.im_) / znamenatel;
    double new_im = (this->im_ * other.re_ - this->re_ * other.im_) / znamenatel;
    re_ = new_re;
    im_ = new_im;
    return *this;
}

double Complex::Real() const {
    return re_;
}
double Complex::Imag() const {
    return im_;
}
void Complex::Real(double new_re) {
    re_ = new_re;
}
void Complex::Imag(double new_im) {
    im_ = new_im;
}
double Complex::Abs() const {
    return (std::hypot(re_, im_));
}
Complex operator+(const Complex& left, const Complex& right) {
    return Complex(left.re_ + right.re_, left.im_ + right.im_);
}
Complex operator-(const Complex& left, const Complex& right) {
    return Complex(left.re_ - right.re_, left.im_ - right.im_);
}
Complex operator*(const Complex& left, const Complex& right) {
    return Complex(left.re_ * right.re_ - left.im_ * right.im_, left.re_ * right.im_ + left.im_ * right.re_);
}
Complex operator/(const Complex& left, const Complex& right) {
    double znamenatel = right.re_ * right.re_ + right.im_ * right.im_;
    if (znamenatel == 0.0)
        throw std::runtime_error("Ошибка: деление на ноль");
    double new_re = (left.re_ * right.re_ + left.im_ * right.im_) / znamenatel;
    double new_im = (left.im_ * right.re_ - left.re_ * right.im_) / znamenatel;
    return Complex(new_re, new_im);
}

std::ostream& operator<<(std::ostream& os, const Complex& other) {
    os << other.re_;
    if (other.im_ >= 0.0) {
        os << " + " << other.im_ << "i";
    } else {
        os << " - " << std::abs(other.im_) << "i";
    }
    return os;
}
std::istream& operator>>(std::istream& is, Complex& other) {
    is >> other.re_ >> other.im_;
    return is;
}