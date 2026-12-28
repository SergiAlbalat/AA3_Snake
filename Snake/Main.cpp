#define FRAME_RATE 150

#include <iostream>
#include <thread>
#include <chrono>
#include "Movement.h"
#include "Keyboard.h"
#include "Player.h"
void main() {

    bool bGameOver = false;
    std::vector<Position> player;
    InitializePlayer(player);
    //While game is not over execute game loop
    while (!bGameOver) {

        //Sleep main thread to control game speed execution
        std::this_thread::sleep_for(std::chrono::milliseconds(FRAME_RATE));
        //CheckMovement();
    }
}
