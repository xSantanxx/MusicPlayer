#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
#include <iostream>
#include <string>

int main() {
    ma_engine engine;
    if(ma_engine_init(nullptr, &engine) != MA_SUCCESS){
        std::cout << "Couldn't start audio\n";
        return 1;
    }

    ma_sound song;
    if(ma_sound_init_from_file(&engine, "song.mp3", 0, nullptr, nullptr, &song) != MA_SUCCESS){
        std::cout << "Couldn't play song.mp3\n";
        ma_engine_uninit(&engine);
        return 1;
    };
    
    ma_sound_start(&song);

    std::string command;
    while(true){
        std::cout << "pause, play, restart, loud, quiet, default, quit: ";
        if(!std::getline(std::cin, command) || command == "quit") break;

        if (command == "pause") ma_sound_stop(&song);
        else if (command == "play") ma_sound_start(&song);
        else if (command == "loud") ma_sound_set_volume(&song, 2.0f);
        else if (command == "quiet") ma_sound_set_volume(&song, 0.3f);
        else if (command == "default") ma_sound_set_volume(&song, 1.0f);
        else if (command == "restart") ma_sound_seek_to_pcm_frame(&song, 0);
        else std::cout << "Unknown command\n";
    }

    ma_sound_uninit(&song);
    ma_engine_uninit(&engine);
}

