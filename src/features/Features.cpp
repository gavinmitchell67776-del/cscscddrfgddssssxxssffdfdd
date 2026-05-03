#include "Features.hpp"
#include "../core/Memory.hpp"
#include "../core/Offsets.hpp"
#include "../core/Globals.hpp"

// Resolve a CHandle (network handle) to a raw entity pointer
static uintptr_t ResolveHandle(uintptr_t entList, uint32_t handle) {
    if (handle == 0xFFFFFFFF) return 0;
    uint32_t idx = handle & 0x7FFF;
    uintptr_t entry = Memory::Read<uintptr_t>(entList + 0x10 + 8 * (idx >> 9));
    if (!entry) return 0;
    return Memory::Read<uintptr_t>(entry + 120 * (idx & 0x1FF));
}

std::vector<Entity> CollectEnemies(int localTeam) {
    std::vector<Entity> out;
    out.reserve(20);

    uintptr_t entList = Memory::Read<uintptr_t>(mem.client + offsets::dwEntityList);
    if (!entList) return out;

    // Slots 1..64 hold CCSPlayerController objects, NOT pawns.
    // Walk controllers, read their m_hPlayerPawn, then resolve that handle
    // to the actual pawn entity (which lives at a higher slot index).
    for (int i = 1; i <= 64; ++i) {
        uintptr_t listEntry = Memory::Read<uintptr_t>(entList + 0x10 + 8 * (i >> 9));
        if (!listEntry) continue;

        uintptr_t controller = Memory::Read<uintptr_t>(listEntry + 120 * (i & 0x1FF));
        if (!controller) continue;

        uint32_t pawnHandle = Memory::Read<uint32_t>(controller + offsets::m_hPlayerPawn);
        uintptr_t pawn = ResolveHandle(entList, pawnHandle);
        if (!pawn) continue;

        Entity e; e.pawn = pawn;
        if (!e.Alive())             continue;
        if (e.Team() == localTeam)  continue;
        out.push_back(e);
    }
    return out;
}