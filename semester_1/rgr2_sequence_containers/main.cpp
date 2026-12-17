#include "Track.h"
#include "MusicManager.h"
#include <iostream>

int main() {
    try {
        Track t1(1, "Northern Lights", {"Aurora"}, 215);
        Track t2(2, "Glass Sky", {"Artist One", "Artist Two"}, 194);
        Track t3(3, "Late Bus", {}, 128);
        Track t4(4, "Echoes", {"Synth Band"}, 250);
        Track t5(5, "Morning Dew", {"Solo"}, 175);

        MusicManager player(5, 2, "history.txt");

        player.add_to_playlist(t1);
        player.add_to_playlist(t2);
        player.add_to_playlist(t3);
        player.add_to_playlist(t4);
        player.add_to_playlist(t5);

        player.play_track_by_number(1);
        std::cout << "Старт: " << player.get_current_track() << '\n';

        player.rewind_tracks_forward(1);
        std::cout << "Вперёд на 1: " << player.get_current_track() << '\n';

        player.rewind_tracks_backward(1);
        std::cout << "Назад на 1: " << player.get_current_track() << '\n';

        player.swap_tracks(0, 1);
        std::cout << "Поменяли 0 и 1, текущий: " << player.get_current_track() << '\n';

        player.add_at_back(t4);
        player.add_at_front(t5);

        while (player.play_next_track()) {
            std::cout << "Далее / очередь: " << player.get_current_track() << '\n';
        }

        if (player.remove_from_history(2)) {
            std::cout << "Трек #2 удалён из истории\n";
        }
    } catch (const std::exception& ex) {
        std::cout << "Ошибка: " << ex.what() << '\n';
        return 1;
    }
    return 0;
}