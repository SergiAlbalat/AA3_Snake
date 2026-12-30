#pragma once
#include "Player.h"

/// <summary>
/// Imprime el tablero, la manzana y la posicion actual del jugador.
/// </summary>
void PrintBoard(short, std::pair<short, short>, const std::vector<Position>&);
std::pair<short, short> GetBoardCenter();
bool CheckBorderPosition(std::pair<short, short>);
std::pair<short, short> GetNewApplePosition(const std::vector<Position> player);