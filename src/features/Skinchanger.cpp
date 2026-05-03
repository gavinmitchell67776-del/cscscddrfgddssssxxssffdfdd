#include "Skinchanger.hpp"
#include "Memory.hpp"
#include "Offsets.hpp"
#include "Globals.hpp"  // for `mem`
#include <cstring>

namespace skinchanger {

std::vector<SkinConfig> loadout = {
    { 7,    941,  0.01f, 661,  -1,   "" },              // AK-47 Wildfire FN
    { 9,    344,  0.10f, 420,  1337, "lo's lore" },     // AWP Dragon Lore MW
    { 61,   1034, 0.05f, 0,    -1,   "" },              // USP-S Kill Confirmed
    { 60,   652,  0.07f, 12,   -1,   "" },              // M4A1-S Hyper Beast
    { 4,    38,   0.00f, 600,  -1,   "" },              // Glock Fade
    { 507,  417,  0.00f, 1,    -1,   "" },              // Karambit Doppler Sapphire
    { 5031, 10037,0.06f, 0,    -1,   "" },              // Sport Pandora's Box
};

static uintptr_t ResolveHandle(uint32_t handle) {
    if (handle == 0xFFFFFFFF) return 0;
    uint32_t idx = handle & 0x7FFF;
    uintptr_t entList = Memory::Read<uintptr_t>(mem.client + offsets::dwEntityList);
    uintptr_t entry = Memory::Read<uintptr_t>(entList + 0x10 + 8 * (idx >> 9));
    if (!entry) return 0;
    return Memory::Read<uintptr_t>(entry + 120 * (idx & 0x1FF));
}

void Apply(uintptr_t localPawn) {
    if (!localPawn) return;

    // pawn → weapon services
    uintptr_t wepSvc = Memory::Read<uintptr_t>(localPawn + offsets::m_pWeaponServices);
    if (!wepSvc) return;

    // m_hMyWeapons is a CNetworkUtlVectorBase<CHandle> on CPlayer_WeaponServices.
    // Layout:  +0x00 = count, +0x08 = pointer to handle array
    int       count   = Memory::Read<int>(wepSvc + offsets::m_hMyWeapons);
    uintptr_t handles = Memory::Read<uintptr_t>(wepSvc + offsets::m_hMyWeapons + 0x8);
    if (count <= 0 || count > 64 || !handles) return;

    for (int i = 0; i < count; ++i) {
        uint32_t h = Memory::Read<uint32_t>(handles + i * 4);
        uintptr_t weapon = ResolveHandle(h);
        if (!weapon) continue;

        // weapon → m_AttributeManager → m_Item → m_iItemDefinitionIndex
        uintptr_t item = weapon + offsets::m_AttributeManager + offsets::m_Item;
        int defIdx = Memory::Read<int>(item + offsets::m_iItemDefinitionIndex);

        for (auto& cfg : loadout) {
            bool isKnife  = (defIdx >= 500  && defIdx <= 525);
            bool cfgKnife = (cfg.weaponDefIndex >= 500  && cfg.weaponDefIndex <= 525);
            bool isGlove  = (defIdx >= 5027 && defIdx <= 5040);
            bool cfgGlove = (cfg.weaponDefIndex >= 5027 && cfg.weaponDefIndex <= 5040);

            if (defIdx != cfg.weaponDefIndex
                && !(isKnife && cfgKnife)
                && !(isGlove && cfgGlove))
                continue;

            // Override defIdx for knives/gloves (model swap)
            if ((isKnife && cfgKnife) || (isGlove && cfgGlove))
                Memory::Write<int>(item + offsets::m_iItemDefinitionIndex, cfg.weaponDefIndex);

            // Quality (orange = stattrak, unique = normal)
            Memory::Write<int>(item + offsets::m_iEntityQuality, cfg.statTrak >= 0 ? 9 : 4);

            // ── NEW PATH: fallback fields are on C_EconEntity (the weapon itself),
            //              NOT inside m_Item like in pre-2026 builds.
            Memory::Write<int>  (weapon + offsets::m_nFallbackPaintKit,  cfg.paintKit);
            Memory::Write<int>  (weapon + offsets::m_nFallbackSeed,      cfg.seed);
            Memory::Write<float>(weapon + offsets::m_flFallbackWear,     cfg.wear);
            Memory::Write<int>  (weapon + offsets::m_nFallbackStatTrak,  cfg.statTrak);

            // Custom name tag — still on the inner item view
            if (!cfg.nameTag.empty()) {
                char buf[32]{};
                strncpy_s(buf, cfg.nameTag.c_str(), sizeof(buf) - 1);
                Memory::WriteRaw(item + offsets::m_szCustomName, buf, sizeof(buf));
            }

            break;  // matched this weapon, stop scanning loadout
        }
    }
}

} // namespace skinchanger