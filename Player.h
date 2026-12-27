#pragma once
#include "miniaudio.h"
#include <iostream>
#include <filesystem>
#include <vector>
#include <string>

class Player {
    public:
        Player();
        ~Player();

        void play();
        void pause();
        void next();
        void previous();
        void restart();
        void loud();
        void quiet();
        void defaultVolume();
        void decode();
        void stream();
        void quit();
    
    private:
        void loadCurrent();

        ma_engine engine;
        ma_sound song;
        std::vector<std::string> playlist;
        std::size_t current;
        bool loaded = false;
        ma_uint64 position = 0;
};