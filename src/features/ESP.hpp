#pragma once
#include "Entity.hpp"
#include <vector>

struct EspBox { float x, y, w, h; int hp; };

namespace features {
    void UpdateEspCache(const std::vector<Entity>& enemies, const float vm[16]);
    const std::vector<EspBox>& GetEspBoxes();
}