#pragma once
#include "Track.h"
#include <vector>
#include <string>
#include <deque>
#include <list>

class MusicManager{
private:
    std::vector<Track> playlist;
    std::deque<Track> play_next;
    std::list<Track> history;

    size_t current_index = 0;
    bool has_current_track = false;
    bool has_queued_track = false;
    Track current_queued_track;
    int max_history_size = 50;
    int save_every_k = 3;
    int unsaved_count = 0;
    std::string filename = "history.txt";
    void save_history() const;
    void add_to_history(const Track& track);
public:
    MusicManager(int m, int k, const std::string& filename);

    void add_to_playlist(const Track& track);
    bool play_track_by_number(size_t num);
    bool rewind_tracks_forward(int n);
    bool rewind_tracks_backward(int n);
    bool swap_tracks(const size_t first_idx, const size_t second_idx);
    const Track& get_current_track() const;

    void add_at_front(const Track& track);
    void add_at_back(const Track& track);
    bool play_next_track();
    
    bool remove_from_history(int track_id);
};