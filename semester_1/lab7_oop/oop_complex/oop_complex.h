#pragma once

#include <iostream>

class Complex {
private:
    double re_;
    double im_;

public:
    Complex();

    Complex(double re_, double im_ = 0.0);

    Complex(const Complex& other);

    Complex& operator=(const Complex& other);

    bool operator==(const Complex& other) const;
    bool operator!=(const Complex& other) const;


    Complex operator+() const;
    Complex operator-() const;
    
    friend Complex operator+(const Complex& left, const Complex& right);
    friend Complex operator-(const Complex& left, const Complex& right);
    friend Complex operator*(const Complex& left, const Complex& right);
    friend Complex operator/(const Complex& left, const Complex& right);

    Complex& operator+=(const Complex& other);
    Complex& operator-=(const Complex& other);
    Complex& operator*=(const Complex& other);
    Complex& operator/=(const Complex& other);

    friend std::ostream& operator<<(std::ostream& os, const Complex& other);
    friend std::istream& operator>>(std::istream& is, Complex& other);

    double Real() const;
    double Imag() const;
    void Real(double new_re);
    void Imag(double new_im);
    double Abs() const;
    };