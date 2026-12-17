#include "MusicManager.h"
#include <utility>
#include <fstream>
#include <stdexcept>

MusicManager::MusicManager(int m, int k, const std::string& filename)
: max_history_size(m), save_every_k(k), filename(filename){
    if (max_history_size < 0)
        throw std::invalid_argument("max_history_size must be non-negative");
    if (save_every_k <= 0) {
        throw std::invalid_argument("save_every_k must be positive");
    }
}

void MusicManager::add_to_playlist(const Track& track){
    for (const Track& idx : playlist) {
        if (idx.id == track.id)
            throw std::invalid_argument("Track with this id already exist");
    }
    playlist.push_back(track);
}
bool MusicManager::play_track_by_number(size_t num){
    if (num == 0 || num > playlist.size())
    return false;
    current_index = num -  1;
    has_current_track = true;
    has_queued_track = false;
    add_to_history(playlist[current_index]);
    return true;
}
bool MusicManager::rewind_tracks_forward(int n){
    if (n <= 0)
        return false;
    if (has_current_track == false || playlist.empty())
        return false;
    if (n > playlist.size() - 1 - current_index)
        return false;
    current_index += n;
    has_queued_track = false;
    add_to_history(playlist[current_index]);
    return true;
}
bool MusicManager::rewind_tracks_backward(int n){
    if (n <= 0)
        return false;
    if (has_current_track == false || playlist.empty())
        return false;
    if (n > current_index)
        return false;
    current_index -= n;
    has_current_track = true;
    has_queued_track = false;
    add_to_history(playlist[current_index]);
    return true;
}
bool MusicManager::swap_tracks(const size_t first_idx, const size_t second_idx){
    if (first_idx >= playlist.size() || second_idx >= playlist.size())
        return false;
    if (first_idx == second_idx)
        return false;
    std::swap(playlist[first_idx], playlist[second_idx]);
    if (has_current_track){
        if (current_index == first_idx){
            current_index = second_idx;
        }
        else if (current_index == second_idx){
            current_index = first_idx;
        }
    }
    return true;
}
const Track& MusicManager::get_current_track() const{
    if (has_queued_track)
        return current_queued_track;
    if (!has_current_track || current_index >= playlist.size())
        throw std::out_of_range("Out of range");
    return playlist[current_index];
}
void MusicManager::add_at_front(const Track& track){
    play_next.push_front(track);
}

void MusicManager::add_at_back(const Track& track){
    play_next.push_back(track);
}
bool MusicManager::play_next_track(){
    if (!play_next.empty()) {
        Track play_next_track = play_next.front();
        play_next.pop_front();
        current_queued_track = play_next_track;
        has_queued_track = true;
        add_to_history(play_next_track);
        return true;
    }
    if (!has_current_track && !playlist.empty()) {
        return play_track_by_number(1);
    }
    return rewind_tracks_forward(1);
}
void MusicManager::save_history() const{
    std::ofstream fout{filename};
    if (!fout.is_open())
        return;
    for (const Track& track : history){
        fout << track << '\n';
    }
}
void MusicManager::add_to_history(const Track& track){
    if (max_history_size == 0) {
        return;
    }
    history.push_front(track);
    while (static_cast<int>(history.size()) > max_history_size){
        history.pop_back();
    }
    unsaved_count++;
    if(unsaved_count >= save_every_k){
        save_history();
        unsaved_count = 0;
    }
}
bool MusicManager::remove_from_history(int track_id){
    for (auto i = history.begin(); i != history.end(); ++i){
        if (i->id == track_id){
            history.erase(i);
            save_history();
            return true;
        }
    }
    return false;
}