#pragma once
#include <vector>
#include <string>
#include <cstdint>

struct SkinConfig {
    int   weaponDefIndex;
    int   paintKit;
    float wear;
    int   seed;
    int   statTrak;     // -1 = none
    std::string nameTag;
};

namespace skinchanger {
    extern std::vector<SkinConfig> loadout;
    void Apply(uintptr_t localPawn);
}