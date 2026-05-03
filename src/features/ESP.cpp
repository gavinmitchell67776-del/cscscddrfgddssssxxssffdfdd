#include "ESP.hpp"
#include "Globals.hpp"
#include <mutex>
#include <cmath>

static std::vector<EspBox> g_boxes;
static std::mutex          g_mx;

void features::UpdateEspCache(const std::vector<Entity>& enemies, const float vm[16]) {
    std::lock_guard<std::mutex> lk(g_mx);
    g_boxes.clear();
    if (!cfg::esp_enabled) return;
    for (auto& e : enemies) {
        Vec3 origin = e.Origin();
        Vec3 head   = e.BonePos(6);
        float bx, by, hx, hy;
        if (!W2S(vm, origin, bx, by, cfg::screen_w, cfg::screen_h)) continue;
        if (!W2S(vm, head,   hx, hy, cfg::screen_w, cfg::screen_h)) continue;
        float h = std::abs(by - hy);
        float w = h * 0.45f;
        g_boxes.push_back({ hx - w/2, hy, w, h, e.Health() });
    }
}

const std::vector<EspBox>& features::GetEspBoxes() {
    std::lock_guard<std::mutex> lk(g_mx);
    return g_boxes;
}