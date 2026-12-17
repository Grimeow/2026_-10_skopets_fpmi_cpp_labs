#include "Track.h"
#include <stdexcept>

Track::Track(): id(0), title(""), singers{}, duration(0){}
Track::Track(int id, const std::string& title, const std::vector<std::string>& singers, int duration)
: id(id), title(title), singers(singers), duration(duration){
    if(duration < 0){
        throw std::invalid_argument("Track duration is negative");
    }
}
std::ostream& operator<<(std::ostream& os, const Track& track){
    if (track.duration < 0){
        throw std::invalid_argument("Track duration is negative");
    }
    os << "#" << track.id << " - " << track.title << " ";
    if (track.singers.empty())
        os << "Unknown";
    else{
        for (size_t i = 0; i < track.singers.size(); ++i){
            if (i > 0)
                os << ", ";
            os << track.singers[i];
        }
    }
    int min = track.duration / 60;
    int sec = track.duration % 60;
    os << " (" << min << ":";
    if (sec < 10)
        os << "0";
    os << sec << ")";
return os;
}   