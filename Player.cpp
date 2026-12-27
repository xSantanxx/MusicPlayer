#include "Player.h"
#include <iostream>
#include <filesystem>
#include <vector>
#include <string>

ma_uint32 soundFlags = MA_SOUND_FLAG_DECODE;

bool loadSong(ma_engine& engine, ma_sound& song, const std::string& path){
    if (ma_sound_init_from_file(&engine, path.c_str(), soundFlags, nullptr, nullptr, &song) != MA_SUCCESS){
        std::cout << "Couldn't play: " << path << "\n";
        return false;
    }
    ma_sound_start(&song);
    std::cout << "Now playing: " << path << "\n";
    return true;
}

Player::Player() {
    current = 0;

    for (const auto& entry : std::filesystem::directory_iterator("music")) {
        if(entry.path().extension() == ".mp3") {
            playlist.push_back(entry.path().string());
        }
    }

    std::sort(playlist.begin(), playlist.end());

    if(playlist.empty()) {
        std::cout << "No songs found in music directory\n";
        exit(1);
    }

    if(ma_engine_init(nullptr, &engine) != MA_SUCCESS){
        std::cout << "Couldn't start audio\n";
        exit(1);
    }

    loadCurrent();
}

void Player::loadCurrent() {
    loaded = loadSong(engine, song, playlist[current]);
}

Player::~Player() {
    if (loaded) ma_sound_uninit(&song);
    ma_engine_uninit(&engine);
}

void Player::play() {
    ma_sound_start(&song);
}

void Player::pause() {
    ma_sound_stop(&song);
}

void Player::next() {
    if (loaded) ma_sound_uninit(&song);
    current = (current + 1) % playlist.size();
    loadCurrent();
}

void Player::previous() {
    if (loaded) ma_sound_uninit(&song);
    current = (current + playlist.size() - 1) % playlist.size();
    loadCurrent();
}

void Player::restart() {
    ma_sound_seek_to_pcm_frame(&song, 0);
}

void Player::loud() {
    ma_sound_set_volume(&song, 2.0f);
}

void Player::quiet() {
    ma_sound_set_volume(&song, 0.3f);
}

void Player::defaultVolume() {
    ma_sound_set_volume(&song, 1.0f);
}

void Player::decode() {
    ma_sound_get_cursor_in_pcm_frames(&song, &position);
    if (loaded) ma_sound_uninit(&song);
    soundFlags = MA_SOUND_FLAG_DECODE;
    loadCurrent();
    ma_sound_seek_to_pcm_frame(&song, position);
}

void Player::stream() {
    ma_sound_get_cursor_in_pcm_frames(&song, &position);
    soundFlags = MA_SOUND_FLAG_STREAM;
    if (loaded) ma_sound_uninit(&song);
    loadCurrent();
    ma_sound_seek_to_pcm_frame(&song, position);
}

void Player::quit() {
    if (loaded) ma_sound_uninit(&song);
    ma_engine_uninit(&engine);
    exit(0);
}