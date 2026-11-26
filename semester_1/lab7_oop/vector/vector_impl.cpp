#include "vector_impl.h"
#include <algorithm>
#include <stdexcept>
#include <utility>
#include <initializer_list>
#include <iostream>

Vector::Vector() : data(nullptr), size(0), capacity(0) {
}
Vector::Vector(size_t size) : data(nullptr), size(size), capacity(size) {
    if (size > 0)
        data = new int[size]();
}
Vector::Vector(std::initializer_list<int> list)
    : data(nullptr), size(list.size()), capacity(list.size()) {
    if (size > 0) {
        data = new int[size];
        std::copy(list.begin(), list.end(), data);
    }
}
Vector::Vector(const Vector& other)
    : data(nullptr), size(other.size), capacity(other.capacity) {
    if (capacity > 0) {
        data = new int[capacity];
        std::copy(other.data, other.data + size, data);
    }
}
Vector& Vector::operator=(const Vector& other) {
    if (this != &other) {
        Vector temp(other);
        Swap(temp);
    }
    return *this;
}
Vector::~Vector() {
    delete[] data;
}
void Vector::Swap(Vector& other) {
    std::swap(other.data, data);
    std::swap(other.size, size);
    std::swap(other.capacity, capacity);
}
int& Vector::operator[](size_t index) {
    return data[index];
}
const int& Vector::operator[](size_t index) const{
    return data[index];
}
int& Vector::At(size_t index) {
    if (index >= size) {
        throw std::out_of_range("Индекс за рамками массива");
    }
    return data[index];
}
const int& Vector::At(size_t index) const {
    if (index >= size) {
        throw std::out_of_range("Индекс за рамками массива");
    }
    return data[index];
}
size_t Vector::Size() const{
    return size;
}
size_t Vector::Capacity() const {
    return capacity;
}
void Vector::PushBack(int value) {
    if (size == capacity) {
        if (capacity == 0)
            Reserve(1);
        else
            Reserve(capacity * 2);
    }
    data[size++] = value;
}
void Vector::PopBack() {
    if (size > 0)
        size--;
}
void Vector::Clear() {
    size = 0;
}
void Vector::Reserve(size_t new_capacity) {
    if (new_capacity <= capacity)
        return;
    int* new_data = new int[new_capacity];
    if (size > 0) {
        std::copy(data, data + size, new_data);
    }
    delete[] data;
    data = new_data;
    capacity = new_capacity;
}
std::ostream& operator<<(std::ostream& os, const Vector& other) {
    os << "[";
    for (size_t i = 0; i < other.size; i++) {
        os << other[i];
        if (i + 1 < other.size) {
            os << ", ";
        }
    }
    os << "]";
    return os;
}