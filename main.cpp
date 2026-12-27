#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
#include <iostream>
#include <filesystem>
#include <vector>
#include <string>

bool loadSong(ma_engine& engine, ma_sound& song, const std::string& path){
    if (ma_sound_init_from_file(&engine, path.c_str(), MA_SOUND_FLAG_STREAM, nullptr, nullptr, &song) != MA_SUCCESS){
        std::cout << "Couldn't play: " << path << "\n";
        return false;
    }
    ma_sound_start(&song);
    std::cout << "Now playing: " << path << "\n";
    return true;
}

int main() {

    std::vector<std::string> playlist;
    for (const auto& entry : std::filesystem::directory_iterator("music")) {
        if(entry.path().extension() == ".mp3") {
            playlist.push_back(entry.path().string());
        }
    }

    std::sort(playlist.begin(), playlist.end());

    if(playlist.empty()) {
        std::cout << "No songs found in music directory\n";
        return 1;
    }

    ma_engine engine;
    if(ma_engine_init(nullptr, &engine) != MA_SUCCESS){
        std::cout << "Couldn't start audio\n";
        return 1;
    }

    ma_sound song;
    std::size_t current = 0;
    bool loaded = loadSong(engine, song, playlist[current]);

    std::string command;
    while(true){
        std::cout << "pause, play, restart, loud, quiet, default, next, previous, quit: ";
        if(!std::getline(std::cin, command) || command == "quit") break;

        if (command == "next" || command == "previous") {
            if (loaded) ma_sound_uninit(&song);
            std::size_t step = (command == "next") ? 1 : playlist.size() - 1;
            current = (current + step) % playlist.size();
            loaded = loadSong(engine, song, playlist[current]);
        }
        else if (command == "pause") ma_sound_stop(&song);
        else if (command == "play") ma_sound_start(&song);
        else if (command == "loud") ma_sound_set_volume(&song, 2.0f);
        else if (command == "quiet") ma_sound_set_volume(&song, 0.3f);
        else if (command == "default") ma_sound_set_volume(&song, 1.0f);
        else if (command == "restart") ma_sound_seek_to_pcm_frame(&song, 0);
        else std::cout << "Unknown command\n";
    }

    if (loaded) ma_sound_uninit(&song);
    ma_engine_uninit(&engine);
}

