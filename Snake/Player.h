#pragma once

#include <vector>
#include <utility>
using Position = std::pair<short, short>;

struct Player
{
    std::vector<Position> segments;
};

void InitializePlayer(Player& player);