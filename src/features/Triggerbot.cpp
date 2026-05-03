#include "Triggerbot.hpp"
#include "Entity.hpp"
#include <Windows.h>

void features::Triggerbot(uintptr_t localPawn, int localTeam) {
    if (!localPawn) return;
    int idx = Memory::Read<int>(localPawn + offsets::m_iIDEntIndex);
    if (idx <= 0 || idx >= 64) return;
    uintptr_t list = Memory::Read<uintptr_t>(mem.client + offsets::dwEntityList);
    uintptr_t entry = Memory::Read<uintptr_t>(list + 0x10 + 8 * (idx >> 9));
    if (!entry) return;
    uintptr_t target = Memory::Read<uintptr_t>(entry + 120 * (idx & 0x1FF));
    if (!target) return;
    Entity tgt; tgt.pawn = target;
    if (!tgt.Alive() || tgt.Team() == localTeam) return;

    static DWORD lastFire = 0;
    DWORD now = GetTickCount();
    if (now - lastFire < 60) return;
    lastFire = now;

    INPUT a{}, b{};
    a.type = b.type = INPUT_MOUSE;
    a.mi.dwFlags = MOUSEEVENTF_LEFTDOWN;
    b.mi.dwFlags = MOUSEEVENTF_LEFTUP;
    SendInput(1, &a, sizeof(a)); Sleep(8); SendInput(1, &b, sizeof(b));
}