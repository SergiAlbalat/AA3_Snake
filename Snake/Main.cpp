#define FRAME_RATE 150

#include <iostream>
#include <thread>
#include <chrono>
#include <stdlib.h>
#include <time.h>
#include "Movement.h"
#include "Keyboard.h"
#include "Config.h"
#include "Board.h"

void main() {
    //inicializar random
    srand(time(NULL));

    bool bGameOver = false;
    short score = 0;
    std::pair<short, short> applePosition;

    applePosition = GetBoardRandomPosition();

    //While game is not over execute game loop
    while (!bGameOver) {
        system("cls");
        PrintBoard(score, applePosition);
        //Sleep main thread to control game speed execution
        std::this_thread::sleep_for(std::chrono::milliseconds(FRAME_RATE));
        //CheckMovement();
    }
}
