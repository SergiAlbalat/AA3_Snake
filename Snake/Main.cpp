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
#include "Player.h"

/// <summary>
/// Punto de entrada y bucle principal del juego.
/// </summary>
void main() {
    //inicializar random
    srand(time(NULL));

    bool bGameOver = false;
    short score = 0;
    short lastDirection = RIGHT; //1=arriba, 2=abajo, 3=izquierda, 4=derecha
    std::pair<short, short> applePosition;

    std::vector<Position> player;
    InitializePlayer(player);

    applePosition = GetNewApplePosition(player);

    //Game Loop
    while (!bGameOver) {
        //Detectar input del jugador
        if (CheckMovement()) {
            lastDirection = CheckKey(lastDirection);
        }

        //Detectar GameOver
        if (CheckNextPosition(player, lastDirection)) {
            bGameOver = true;
        }

        //MoverJugador
        if (GetNextPosition(player[0], lastDirection) == applePosition) {
            PlayerGrow(player, lastDirection);
            applePosition = GetNewApplePosition(player);
            score++;
        }
        else {
            MovePlayer(player, lastDirection);
        }

        //Imprimir pantalla
        system("cls");
        PrintBoard(score, applePosition, player);

        //Sleep main thread to control game speed execution
        std::this_thread::sleep_for(std::chrono::milliseconds(FRAME_RATE));
    }
}
