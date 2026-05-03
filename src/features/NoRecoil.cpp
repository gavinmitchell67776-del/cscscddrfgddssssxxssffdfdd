#include "NoRecoil.hpp"
#include "Memory.hpp"
#include "Offsets.hpp"
#include "Math.hpp"
#include <Windows.h>

void features::NoRecoil(uintptr_t localPawn) {
    if (!localPawn) return;
    int shots = Memory::Read<int>(localPawn + offsets::m_iShotsFired);
    if (shots <= 1) return;  // first shot has no recoil to compensate

    // Chain: pawn → m_pCameraServices → m_vecCsViewPunchAngle (QAngle)
    uintptr_t cam = Memory::Read<uintptr_t>(localPawn + offsets::m_pCameraServices);
    if (!cam) return;

    Vec3 punch = Memory::Read<Vec3>(cam + offsets::m_vecCsViewPunchAngle);

    // QAngle layout: x=pitch (up/down), y=yaw (left/right), z=roll
    INPUT in{}; in.type = INPUT_MOUSE; in.mi.dwFlags = MOUSEEVENTF_MOVE;
    in.mi.dx = (LONG)(-punch.y * 8.0f);
    in.mi.dy = (LONG)(-punch.x * 8.0f);
    SendInput(1, &in, sizeof(in));
}