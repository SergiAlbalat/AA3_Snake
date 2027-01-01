#include <iostream>
#include <algorithm>
#include <iterator>
#include "Player.h"
#include "Config.h"
#include "Board.h"

/// <summary>
/// Inicializa la posicion de la cabeza y del cuerpo del jugador en el centro del tablero.
/// </summary>
/// <param name="player">Vector donde se almacenan las posiciones del jugador.</param>
void InitializePlayer(std::vector<Position>& player) {
    player.clear();
	Position center = GetBoardCenter();
	short centerX = center.second;
	short centerY = center.first;
	player.push_back({ centerY, centerX }); // Head
	player.push_back({ centerY, centerX - 1 }); // Body
	player.push_back({ centerY, centerX - 2 }); // Body
}

Position GetNextPosition(Position currentPosition, short lastDirection) {
	switch (lastDirection) {
	case UP:
		currentPosition.first--;
		break;
	case DOWN:
		currentPosition.first++;
		break;
	case LEFT:
		currentPosition.second--;
		break;
	case RIGHT:
		currentPosition.second++;
		break;
	}
	return currentPosition;
}

/// <summary>
/// Comprueba si la siguiente posicion del jugador coincide con una pared o con su cuerpo, excluyendo la cola.
/// </summary>
/// <param name="player">Vector con las posiciones de los segmentos del jugador.</param>
/// <param name="lastDirection">Direccion actual del jugador.</param>
/// <returns>True si la siguiente posicion es una pared o un segmento del cuerpo; en caso contrario, false.</returns>
bool CheckNextPosition(const std::vector<Position>& player, short lastDirection) {
	if (player.empty()) {
		return false;
	}

	Position nextPosition = player[0];
	switch (lastDirection) {
	case UP:
		nextPosition.first--;
		break;
	case DOWN:
		nextPosition.first++;
		break;
	case LEFT:
		nextPosition.second--;
		break;
	case RIGHT:
		nextPosition.second++;
		break;
	default:
		return false;
	}

	if (CheckBorderPosition(nextPosition)) {
		return true;
	}

	if (player.size() > 2) {
		const auto bodyBegin = std::next(player.begin());
		const auto bodyEnd = std::next(player.end(), -1);
		return std::find(bodyBegin, bodyEnd, nextPosition) != bodyEnd;
	}

	return false;
}

/// <summary>
/// Desplaza al jugador segun la ultima direccion recibida.
/// </summary>
/// <param name="player">Vector con las posiciones de los segmentos del jugador.</param>
/// <param name="lastDirection">Ultima direccion valida del jugador.</param>
void MovePlayer(std::vector<Position>& player, short lastDirection) {
	if (player.empty()) {
		return;
	}

	if (lastDirection < UP || lastDirection > RIGHT) {
		return;
	}

	for (short i = player.size() - 1; i > 0; i--) {
		player[i] = player[i - 1];
	}

	player[0] = GetNextPosition(player[0], lastDirection);
}

/// <summary>
/// Desplaza al jugador segun la ultima direccion recibida añadiendo un segmento nuevo al final.
/// </summary>
/// <param name="player">Vector con las posiciones de los segmentos del jugador.</param>
/// <param name="lastDirection">Ultima direccion valida del jugador.</param>
void PlayerGrow(std::vector<Position>& player, short lastDirection) {
	if (player.empty()) {
		return;
	}

	if (lastDirection < UP || lastDirection > RIGHT) {
		return;
	}

	//Añadir una posicion extra igual a la cola del jugador
	player.push_back(player.back());

	//Mover el resto del cuerpo adaptandolo a la nueva cola
	for (short i = player.size() - 2; i > 0; i--) {
		player[i] = player[i - 1];
	}

	player[0] = GetNextPosition(player[0], lastDirection);
}