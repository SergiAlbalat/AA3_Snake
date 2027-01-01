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
	//Prevenir error si player no esta inicializado
	if (player.empty()){
		return false;
	}

	//Guardar las coordenadas de la siguiente posicion en la que la serpiente ira
	Position nextPosition = GetNextPosition(player[0], lastDirection);

	//Devolver el resultado de si la siguiente posicion esta fuera del tablero o en una posicion ocupada por la serpiente(menos su cola porque por el movimiento la evitara y la cabeza ya que esta se encuentra en la casilla anterior)
	return CheckBorderPosition(nextPosition) || std::find(std::next(player.begin()), std::prev(player.end()), nextPosition) != std::prev(player.end());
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