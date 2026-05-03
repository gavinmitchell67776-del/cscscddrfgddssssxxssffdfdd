#pragma once
#include "../core/Memory.hpp"
#include "../core/Offsets.hpp"
#include "Math.hpp"

class Entity {
public:
    uintptr_t pawn = 0;

    bool Valid()     const { return pawn != 0; }
    int  Health()    const { return !pawn ? 0 : Memory::Read<int>(pawn + offsets::m_iHealth); }
    int  Team()      const { return !pawn ? 0 : Memory::Read<int>(pawn + offsets::m_iTeamNum); }
    int  LifeState() const { return !pawn ? 0 : Memory::Read<int>(pawn + offsets::m_lifeState); }
    Vec3 Origin()    const { return !pawn ? Vec3{} : Memory::Read<Vec3>(pawn + offsets::m_vOldOrigin); }
    bool Alive()     const { return Valid() && LifeState() == 0 && Health() > 0; }

    Vec3      BonePos(int boneIdx) const;
    uintptr_t GetActiveWeapon()    const;
};