#pragma once
#include <vector>
#include "Entity.hpp"

namespace features {
    void UpdateEspCache(const std::vector<Entity>& enemies, const float vm[16]);
}

// Free helper used by main.cpp's worker loop
std::vector<Entity> CollectEnemies(int localTeam);