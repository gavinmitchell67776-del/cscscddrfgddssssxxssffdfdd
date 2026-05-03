#include "Bhop.hpp"
#include "Memory.hpp"
#include "Offsets.hpp"
#include <Windows.h>

void features::Bhop(uintptr_t localPawn) {
    if (!localPawn) return;
    if ((GetAsyncKeyState(VK_SPACE) & 0x8000) == 0) return;
    int flags = Memory::Read<int>(localPawn + offsets::m_fFlags);
    constexpr int FL_ONGROUND = 1 << 0;
    Memory::Write<int>(mem.client + offsets::dwForceJump, (flags & FL_ONGROUND) ? 65537 : 256);
}