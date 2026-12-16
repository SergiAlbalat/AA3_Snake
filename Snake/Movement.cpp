#include <iostream>
#include "Movement.h"
#include "Keyboard.h"


void CheckMovement() {
	if (IsWPressed()) {
		std::cout << "w" << std::endl;
	}else if(IsAPressed()) {
		std::cout << "a" << std::endl;
	}
	else if (IsDPressed()) {
		std::cout << "d" << std::endl;
	}
	else if (IsSPressed()) {
		std::cout << "s" << std::endl;
	}
}