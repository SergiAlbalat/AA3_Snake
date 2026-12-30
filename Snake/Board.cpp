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
/// <returns>Resultado de la comprovacion</returns>
bool CheckBorderPosition(std::pair<short, short> coords) {
	return (!NumberInRange(coords.first, 1, HEIGHT - 2) || !NumberInRange(coords.second, 1, WIDTH - 2));
}

/// <summary>
/// Funcion para obtener una posicion aleatoria del tablero
/// </summary>
/// <returns>Coordenadas de la posicion obtenida</returns>
std::pair<short, short> GetBoardRandomPosition() {

	std::pair<short, short> coords;
	
	do {
		coords.first = rand() % HEIGHT;
		coords.second = rand() % WIDTH;
	} while (CheckBorderPosition(coords)); //Para controlar que la posicion no es un borde

	return coords;
}