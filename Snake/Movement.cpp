#include <iostream>
#include "Movement.h"
#include "Keyboard.h"
void WMovement() {
	//std::cout << "w" << std::endl;
	return;
}
void AMovement() {
	//std::cout << "a" << std::endl;
	return;
}
void DMovement() {
	//std::cout << "d" << std::endl;
	return;
}
void SMovement() {
	//std::cout << "s" << std::endl;
	return;
}
void CheckMovement() {
	if (IsWPressed()) {
		WMovement();
	}
	else if(IsAPressed()) {
		AMovement();
	}
	else if (IsDPressed()) {
		DMovement();
	}
	else if (IsSPressed()) {
		SMovement();
	}
}