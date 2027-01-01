#include <iostream>
#include <algorithm>
#include <stdlib.h>
#include <time.h>
#include "Board.h"
#include "Config.h"
#include "Math.h"


/// <summary>
/// Funcion que imprime por pantalla el tablero, la manzana y el jugador.
/// </summary>
/// <param name="player">Posiciones de los segmentos del jugador.</param>
void PrintBoard(short score, std::pair<short, short> applePosition, const std::vector<Position>& player) {
	//TextConstants
	const char HORIZONTAL_BORDER = '-';
	const char VERTICAL_BORDER = '|';
	const char APPLE = 'O';
	const char SNAKEHEAD = 'X';
	const char SNAKEBODY = 'x';

	//ScorePrint
	std::cout << "Score: " << score << std::endl;

	//BoardPrint
	for (short i = 0; i < HEIGHT; i++) {
		for (short j = 0; j < WIDTH; j++) {
			if (i == 0 || i == HEIGHT - 1) {
				std::cout << HORIZONTAL_BORDER;
			}
			else if (j == 0 || j == WIDTH - 1) {
				std::cout << VERTICAL_BORDER;
			}
			else if (player.front() == Position{ i, j }) {
				std::cout << SNAKEHEAD;
			}
			else if (std::find(std::next(player.begin()), player.end(), Position{ i, j }) != player.end()) { //(cppreference, s.f.)
				std::cout << SNAKEBODY;
			}
			else if (applePosition.first == i && applePosition.second == j) {
				std::cout << APPLE;
			}
			else {
				std::cout << " ";
			}
		}
		std::cout << std::endl;
	}
}

/// <summary>
/// Funcion que devuelve la posicion del centro del tablero
/// </summary>
/// <returns>Coordenadas del centro del tablero</returns>
std::pair<short, short> GetBoardCenter() {
	std::pair<short, short> coords;

	coords.first = HEIGHT / 2;
	coords.second = WIDTH / 2;

	return coords;
}

/// <summary>
/// Funcion que comprueba si una posicion del tablero esta en el borde.
/// </summary>
/// <param name="coords">Coordenadas que debe comprobar</param>
/// <returns>Resultado de la comprovacion: True si es fuera del tablero. False si es dentro del tablero</returns>
bool CheckBorderPosition(std::pair<short, short> coords) {
	return (!NumberInRange(coords.first, 1, HEIGHT - 2) || !NumberInRange(coords.second, 1, WIDTH - 2));
}

std::pair<short, short> GetNewApplePosition(const std::vector<Position> player) {

	//Inicializar variable para contener todas las casillas vacias
	std::vector<Position> freeCells;

	//Guardar cada casilla vacia
	for (short i = 1; i < HEIGHT - 1; i++) {
		for (short j = 1; j < WIDTH - 1; j++) {
			Position currentPosition = { i, j };

			if (std::find(player.begin(), player.end(), currentPosition) == player.end()) {
				freeCells.push_back(currentPosition);
			}
		}
	}

	//Obtener casilla random entre todas las casillas vacias
	std::pair<short, short> newPosition;

	newPosition = freeCells[rand() % freeCells.size()];
	return newPosition;
}