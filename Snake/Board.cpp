#include <iostream>
#include "Board.h"
#include "Config.h"

void PrintBoard() {
	//TextConstants
	const std::string HORIZONTAL_BORDER = "-";
	const std::string VERTICAL_BORDER = "|";
	//BoardPrint
	for (short i = 0; i < HEIGHT; i++) {
		for (short j = 0; j < WIDTH; j++) {
			if (i == 0 || i == HEIGHT - 1) {
				std::cout << HORIZONTAL_BORDER;
			}
			else if (j == 0 || j == WIDTH - 1) {
				std::cout << VERTICAL_BORDER;
			}
			else {
				std::cout << " ";
			}
		}
		std::cout << std::endl;
	}
}