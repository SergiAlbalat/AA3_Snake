#include <iostream>
#include "Player.h"
#include "Config.h"

/// <summary>
/// Inicializa la posicion de la cabeza y del cuerpo del jugador en el centro del tablero.
/// </summary>
/// <param name="player">Vector donde se almacenan las posiciones del jugador.</param>
void InitializePlayer(std::vector<Position>& player) {
    player.clear();
	const short centerX = WIDTH / 2; // temporal (waiting for getBoradCenterX() function)
	const short centerY = HEIGHT / 2; // temporal (waiting for getBoradCenterX() function)
	player.push_back({ centerY, centerX }); // Head
	player.push_back({ centerY, static_cast<short>(centerX - 1) }); // Body
	player.push_back({ centerY, static_cast<short>(centerX - 2) }); // Body
	for (short i = 0; i < player.size(); i++) {
		std::cout << "Player Position: (" << player[i].first << ", " << player[i].second << ")" << std::endl;
	}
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

	for (short i = static_cast<short>(player.size()) - 1; i > 0; i--) {
		player[i] = player[i - 1];
	}

	switch (lastDirection) {
	case UP:
		player[0].first--;
		break;
	case DOWN:
		player[0].first++;
		break;
	case LEFT:
		player[0].second--;
		break;
	case RIGHT:
		player[0].second++;
		break;
	}
}
