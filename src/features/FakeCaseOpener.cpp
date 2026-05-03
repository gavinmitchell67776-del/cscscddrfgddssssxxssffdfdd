#include "FakeCaseOpener.hpp"
#include <random>
#include <chrono>

OpenResult FakeCase::OpenRigged(size_t winnerIdx, bool forceStatTrak, float forcedWear) {
    static thread_local std::mt19937 rng(
        (uint32_t)std::chrono::high_resolution_clock::now().time_since_epoch().count());
    std::uniform_real_distribution<float> uf(0.0f, 1.0f);
    if (winnerIdx >= pool.size()) winnerIdx = 0;
    OpenResult r;
    r.item     = pool[winnerIdx];
    r.wear     = (forcedWear >= 0.0f) ? forcedWear : r.item.baseWear + uf(rng) * 0.05f;
    r.seed     = std::uniform_int_distribution<int>(0, 1000)(rng);
    r.statTrak = forceStatTrak;
    return r;
}

std::vector<CaseItem> FakeCase::RollAnimation(const CaseItem& winner, int reelLen) {
    static thread_local std::mt19937 rng(0xC50DECAF);
    std::vector<CaseItem> reel; reel.reserve(reelLen);
    std::uniform_int_distribution<size_t> pick(0, pool.size() - 1);
    for (int i = 0; i < reelLen; ++i) reel.push_back(pool[pick(rng)]);
    if (reelLen > 4) reel[reelLen - 4] = winner;
    if (reelLen > 6)
        for (auto& p : pool) if (p.rarity == "Covert" && p.name != winner.name) {
            reel[reelLen - 5] = p; reel[reelLen - 3] = p; break;
        }
    return reel;
}

void EquipResult(const OpenResult& r, const std::string& nameTag) {
    SkinConfig cfg{
        r.item.weaponDefIdx, r.item.paintKit, r.wear, r.seed,
        r.statTrak ? 0 : -1, nameTag
    };
    auto& lo = skinchanger::loadout;
    bool isKnife = (cfg.weaponDefIndex >= 500 && cfg.weaponDefIndex <= 525);
    bool isGlove = (cfg.weaponDefIndex >= 5027 && cfg.weaponDefIndex <= 5040);
    for (auto it = lo.begin(); it != lo.end(); ) {
        bool mk = isKnife && (it->weaponDefIndex >= 500 && it->weaponDefIndex <= 525);
        bool mg = isGlove && (it->weaponDefIndex >= 5027 && it->weaponDefIndex <= 5040);
        if (it->weaponDefIndex == cfg.weaponDefIndex || mk || mg) it = lo.erase(it);
        else ++it;
    }
    lo.push_back(cfg);
}