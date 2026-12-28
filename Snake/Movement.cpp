#include <iostream>
#include "Movement.h"
#include "Keyboard.h"
#include "Config.h"

/// <summary>
/// Funcion para comprobar si alguna tecla esta pulsada.
/// </summary>
/// <returns>True=Tecla pulsada False=No hay tecla pulsada</returns>
bool CheckMovement() {
	return IsWPressed() || IsSPressed() || IsAPressed() || IsDPressed();
}

/// <summary>
/// Funcion para ver que tecla esta pulsada, hay prioridad entre ellas en el siguiente orden: W, S, A, D
/// </summary>
/// <param name="lastDirection">Ultima direccion en la que la serpiente va para evitar giros de 180 grados</param>
/// <returns>Devuelve 1 si es W, 2 si es S, 3 si es A y 4 si es D</returns>
short CheckKey(short lastDirection) {
	if (IsWPressed() && lastDirection != DOWN) {
		return UP;
	}
	if (IsSPressed() && lastDirection != UP) {
		return DOWN;
	}
	if (IsAPressed() && lastDirection != RIGHT) {
		return LEFT;
	}
	if (IsDPressed() && lastDirection != LEFT) {
		return RIGHT;
	}
	return lastDirection;
}
