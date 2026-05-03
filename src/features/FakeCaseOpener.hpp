#pragma once
#include "Skinchanger.hpp"
#include <string>
#include <vector>
#include <cstdint>

struct CaseItem {
    std::string name, rarity;
    int         weaponDefIdx, paintKit;
    float       baseWear;
    uint32_t    color;
};

struct OpenResult {
    CaseItem item;
    float    wear;
    int      seed;
    bool     statTrak;
};

class FakeCase {
public:
    std::string           name;
    std::vector<CaseItem> pool;
    OpenResult OpenRigged(size_t winnerIdx, bool forceStatTrak, float forcedWear = -1.0f);
    std::vector<CaseItem> RollAnimation(const CaseItem& winner, int reelLen = 50);
};

void EquipResult(const OpenResult& r, const std::string& nameTag = "");