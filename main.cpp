#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
#include "Player.h"
#include <iostream>
#include <filesystem>
#include <vector>
#include <string>

int main() {

    Player player;

    std::string command;
    while(true){
        std::cout << "pause, play, restart, loud, quiet, default, next, previous, decode, stream, quit: ";
        if(!std::getline(std::cin, command) || command == "quit") break;

        if (command == "next") player.next();
        else if (command == "previous") player.previous();
        else if (command == "pause") player.pause();
        else if (command == "play") player.play();
        else if (command == "loud") player.loud();
        else if (command == "quiet") player.quiet();
        else if (command == "default") player.defaultVolume();
        else if (command == "restart") player.restart();
        else if (command == "decode") player.decode();
        else if (command == "stream") player.stream();
        else std::cout << "Unknown command\n";
    }

    return 0;
}

