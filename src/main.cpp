#include <Windows.h>
#include "Memory.hpp"
#include "Globals.hpp"
#include "Entity.hpp"
#include "Math.hpp"
#include "Aimbot.hpp"
#include "Triggerbot.hpp"
#include "ESP.hpp"
#include "Bhop.hpp"
#include "NoRecoil.hpp"
#include "Skinchanger.hpp"
#include "Overlay.hpp"
#include "Features.hpp"

static HMODULE g_self = nullptr;

static DWORD WINAPI WorkerThread(LPVOID) {
    while (!(mem.client = (uintptr_t)GetModuleHandleW(L"client.dll"))) Sleep(200);
    while (!(mem.engine = (uintptr_t)GetModuleHandleW(L"engine2.dll"))) Sleep(200);

    if (!overlay::Init()) { /* keep going even if overlay fails */ }

    while (!cfg::unloading) {
        uintptr_t localPawn = Memory::Read<uintptr_t>(mem.client + offsets::dwLocalPlayerPawn);
        if (!localPawn) {
            Sleep(2);
            continue;
        }
        Entity local; local.pawn = localPawn;
        if (!local.Valid() || !local.Alive()) {
            Sleep(2);
            continue;
        }
        int team = local.Team();

        float vm[16];
        Memory::ReadRaw(mem.client + offsets::dwViewMatrix, vm, sizeof(vm));

        auto enemies = CollectEnemies(team);
        cfg::debug_enemies = (int)enemies.size();
        cfg::debug_shots = Memory::Read<int>(localPawn + offsets::m_iShotsFired);
        
        features::UpdateEspCache(enemies, vm);

        if (cfg::aim_enabled)      features::Aimbot(enemies, vm);
        if (cfg::trigger_enabled)  features::Triggerbot(localPawn, team);
        if (cfg::bhop_enabled)     features::Bhop(localPawn);
        if (cfg::norecoil_enabled) features::NoRecoil(localPawn);
        if (cfg::skinchanger_on)   skinchanger::Apply(localPawn);
        
        Sleep(2);
    }

    overlay::Shutdown();
    FreeLibraryAndExitThread(g_self, 0);
    return 0;
}

BOOL APIENTRY DllMain(HMODULE h, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        g_self = h;
        DisableThreadLibraryCalls(h);
        CreateThread(nullptr, 0, WorkerThread, nullptr, 0, nullptr);
    }
    return TRUE;
}