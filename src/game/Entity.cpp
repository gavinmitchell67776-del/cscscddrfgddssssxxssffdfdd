#include "Entity.hpp"
#include "../core/Globals.hpp"   // for `mem` global

Vec3 Entity::BonePos(int boneIdx) const {
    if (!pawn) return {};
    uintptr_t sceneNode = Memory::Read<uintptr_t>(pawn + offsets::m_pGameSceneNode);
    if (!sceneNode) return {};
    uintptr_t boneArray = Memory::Read<uintptr_t>(sceneNode + offsets::m_pBoneArray);
    if (!boneArray) return {};
    Vec3 pos{};
    Memory::ReadRaw(boneArray + boneIdx * 32, &pos, sizeof(Vec3));
    return pos;
}

uintptr_t Entity::GetActiveWeapon() const {
    if (!pawn) return 0;
    uintptr_t wepSvc = Memory::Read<uintptr_t>(pawn + offsets::m_pWeaponServices);
    if (!wepSvc) return 0;

    uint32_t handle = Memory::Read<uint32_t>(wepSvc + offsets::m_hActiveWeapon);
    if (handle == 0xFFFFFFFF) return 0;

    uint32_t idx = handle & 0x7FFF;
    uintptr_t entList = Memory::Read<uintptr_t>(mem.client + offsets::dwEntityList);
    uintptr_t entry = Memory::Read<uintptr_t>(entList + 0x10 + 8 * (idx >> 9));
    if (!entry) return 0;
    return Memory::Read<uintptr_t>(entry + 120 * (idx & 0x1FF));
}