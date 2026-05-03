#include "ESPUI.hpp"
#include "Globals.hpp"
#include "ESP.hpp"
#include <imgui.h>
#include <algorithm>
#include <cstdio>

void ui::DrawESP() {
    if (!cfg::esp_enabled) return;
    auto* fg = ImGui::GetForegroundDrawList();
    for (auto& b : features::GetEspBoxes()) {
        fg->AddRect({b.x, b.y}, {b.x + b.w, b.y + b.h}, 0xFF00FF00, 0.0f, 0, 1.5f);
        float frac = std::clamp(b.hp / 100.0f, 0.0f, 1.0f);
        fg->AddRectFilled({b.x - 6, b.y}, {b.x - 2, b.y + b.h}, 0xFF202020);
        fg->AddRectFilled({b.x - 6, b.y + b.h * (1 - frac)},
                          {b.x - 2, b.y + b.h}, 0xFF00FF00);
        char hp[8]; std::snprintf(hp, sizeof(hp), "%d", b.hp);
        fg->AddText({b.x + b.w + 2, b.y}, 0xFFFFFFFF, hp);
    }
}