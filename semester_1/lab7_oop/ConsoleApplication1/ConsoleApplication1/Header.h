#pragma once
#include <iostream>
class String {
    size_t size_ = 0;
    char* data_ = nullptr;

public:
    String() = default;
    String(size_t, char);
    String(const String&);
    String& operator=(const String&);
    char& operator[](size_t);
    ~String();
    void Swap(String&);
};