#include <iostream>
#include "Math.h"

/// <summary>
/// Funcion para comprobar si un numero esta en un rango
/// </summary>
/// <param name="number">Numero a comprobar</param>
/// <param name="min">Minimo del rango</param>
/// <param name="max">Maximo del rango</param>
/// <returns>Resultado de la comprovación</returns>
bool NumberInRange(short number, short min, short max) {
	return (number >= min && number <= max);
}