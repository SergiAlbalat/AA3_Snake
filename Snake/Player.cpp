#include <iostream>
#include "Player.h"
#include "Config.h"

void InitializePlayer(std::vector<Position>& player) {
    player.clear();
	const short centerX = WIDTH / 2; // temporal (waiting for getBoradCenterX() function)
	const short centerY = HEIGHT / 2; // temporal (waiting for getBoradCenterX() function)
	player.push_back({ centerX, centerY }); // Head
	player.push_back({ static_cast<short>(centerX - 1), centerY }); // Body
	player.push_back({ static_cast<short>(centerX - 2), centerY }); // Body
	for (short i = 0; i < player.size(); i++) {
		std::cout << "Player Position: (" << player[i].first << ", " << player[i].second << ")" << std::endl;
	}
}
