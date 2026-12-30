#pragma once

#include <vector>
#include <utility>
using Position = std::pair<short, short>;

void InitializePlayer(std::vector<Position>& player);
void MovePlayer(std::vector<Position>& player, short lastDirection);
bool CheckNextPosition(const std::vector<Position>& player, short lastDirection);
void PlayerGrow(std::vector<Position>& player, short lastDirection);
Position GetNextPosition(Position currentPosition, short lastDirection);