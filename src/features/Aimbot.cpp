#include "Aimbot.hpp"
#include "Globals.hpp"
#include <Windows.h>
#include <cmath>

void features::Aimbot(const std::vector<Entity>& enemies, const float vm[16]) {
    if ((GetAsyncKeyState(VK_XBUTTON2) & 0x8000) == 0) return;

    int sw = cfg::screen_w, sh = cfg::screen_h;
    float cx = sw * 0.5f, cy = sh * 0.5f;
    Vec3 bestHead{}; float bestDist = 1e9f;

    for (auto& e : enemies) {
        if (!e.Valid()) continue;
        Vec3 head = e.BonePos(6);
        float sx, sy;
        if (!W2S(vm, head, sx, sy, sw, sh)) continue;
        float d = std::hypot(sx - cx, sy - cy);
        if (d < bestDist && d < cfg::aim_fov) { bestDist = d; bestHead = head; }
    }
    if (bestDist > 1e8f) return;

    float sx, sy; W2S(vm, bestHead, sx, sy, sw, sh);
    INPUT in{}; in.type = INPUT_MOUSE; in.mi.dwFlags = MOUSEEVENTF_MOVE;
    in.mi.dx = (LONG)((sx - cx) / cfg::aim_smooth);
    in.mi.dy = (LONG)((sy - cy) / cfg::aim_smooth);
    SendInput(1, &in, sizeof(in));
}