#pragma once
#include <iostream>
#include <string>
#include <vector>
struct Track{
    int id = 0;
    std::string title;
    std::vector<std::string> singers;
    int duration = 0;
    Track();
    Track(int id, const std::string& title, const std::vector<std::string>& singers, int duration);
    bool operator==(const Track& other) const{
        return id == other.id;
    }
    friend std::ostream& operator<<(std::ostream& os, const Track& track);
};