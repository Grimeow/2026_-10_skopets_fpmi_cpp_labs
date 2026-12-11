#include "Header.h"

String::String() {};
String::String(size_t n, char sym) : size_(n), data_(new char[n]){
    for (size_t i = 0; i < size_; ++i) {
        data_[i] = sym;
    }
}
String::~String() {
    delete[] data_;
}
String::String(const String& other) : size_(other.size_), data_(new char[size_]) {
    //for (size_t i = 0; i < size_; ++i) {
    //    data_[i] = other.data_[i];
    //}
    std::copy(other.data_, other.data_ + size_, data_);
}
String& String::operator=(const String& other) {
    if (this == &other)
        return *this;
    //delete[] data_;
    //size_ = other.size_;
    //data_ = new char[size_];
    //std::copy(other.data_, other.data_ + size_, data_);
    //return *this;

    String copy = other;
    Swap(copy);
}
void String::Swap(String& other) {
    std::swap(size_, other.size_);
    std::swap(data_, other.data_);
}