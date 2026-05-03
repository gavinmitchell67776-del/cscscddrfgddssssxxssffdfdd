#include "CaseUI.hpp"
#include "Cases.hpp"
#include "FakeCaseOpener.hpp"
#include <imgui.h>
#include <cmath>
#include <algorithm>

static FakeCase* g_active = &feverCase;
static int   g_winner = 0;
static bool  g_st = false, g_customWear = false;
static float g_wear = 0.0f;
static char  g_name[32] = "";
static std::vector<CaseItem> g_reel;
static OpenResult g_last;
static bool  g_rolling = false, g_show = false;
static float g_t0 = 0, g_off = 0, g_target = 0;

static const char* RarityLabel(uint32_t c) {
    switch (c) {
        case 0x4B69FF: return "Mil-Spec";   case 0x8847FF: return "Restricted";
        case 0xD32CE6: return "Classified"; case 0xEB4B4B: return "Covert";
        case 0xFFD700: return "Rare Special"; default: return "?";
    }
}

void ui::DrawCase() {
    ImGui::SetNextWindowSize({780, 540}, ImGuiCond_FirstUseEver);
    ImGui::Begin("Case Opener (Rigged)");
    if (ImGui::BeginCombo("Case", g_active->name.c_str())) {
        if (ImGui::Selectable("Fever Case", g_active == &feverCase)) g_active = &feverCase;
        ImGui::EndCombo();
    }
    ImGui::Separator();
    ImGui::Text("Pick your winner:");
    ImGui::BeginChild("grid", {0, 220}, true);
    int cols = 3;
    for (size_t i = 0; i < g_active->pool.size(); ++i) {
        const auto& it = g_active->pool[i];
        ImGui::PushID((int)i);
        ImVec4 tint = ImGui::ColorConvertU32ToFloat4(it.color | 0xFF000000);
        ImGui::PushStyleColor(ImGuiCol_Button,        tint);
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(tint.x*1.3f, tint.y*1.3f, tint.z*1.3f, 1));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive,  tint);
        bool sel = ((int)i == g_winner);
        if (sel) ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 3.0f);
        if (ImGui::Button(it.name.c_str(), {230, 60})) g_winner = (int)i;
        if (sel) ImGui::PopStyleVar();
        ImGui::PopStyleColor(3);
        if (ImGui::IsItemHovered()) {
            ImGui::BeginTooltip();
            ImGui::TextColored(tint, "%s", RarityLabel(it.color));
            ImGui::Text("Paint Kit: %d  |  Min Wear: %.3f", it.paintKit, it.baseWear);
            ImGui::EndTooltip();
        }
        if ((i + 1) % cols != 0) ImGui::SameLine();
        ImGui::PopID();
    }
    ImGui::EndChild();

    ImGui::Checkbox("StatTrak\u2122", &g_st);
    ImGui::SameLine();
    ImGui::Checkbox("Custom Wear", &g_customWear);
    if (g_customWear) ImGui::SliderFloat("Wear", &g_wear, 0.0f, 1.0f, "%.4f");
    ImGui::InputText("Name Tag", g_name, sizeof(g_name));
    ImGui::Separator();

    if (!g_rolling && ImGui::Button("OPEN CASE", {180, 44})) {
        g_last   = g_active->OpenRigged(g_winner, g_st, g_customWear ? g_wear : -1.0f);
        g_reel   = g_active->RollAnimation(g_last.item);
        g_rolling = true; g_show = false;
        g_t0 = (float)ImGui::GetTime();
        g_target = (46.0f * 140.0f + 70.0f) - ImGui::GetWindowWidth() * 0.5f;
        g_off = 0;
    }

    ImGui::Separator();
    ImVec2 origin = ImGui::GetCursorScreenPos();
    auto* dl = ImGui::GetWindowDrawList();
    ImGui::InvisibleButton("reel", {ImGui::GetContentRegionAvail().x, 110});
    dl->PushClipRect(origin, {origin.x + ImGui::GetWindowWidth(), origin.y + 110}, true);

    if (g_rolling) {
        float t = std::min(((float)ImGui::GetTime() - g_t0) / 6.0f, 1.0f);
        g_off = (1.0f - powf(1.0f - t, 3.0f)) * g_target;
        if (t >= 1.0f) {
            g_rolling = false; g_show = true;
            EquipResult(g_last, g_name);
        }
    }

    for (size_t i = 0; i < g_reel.size(); ++i) {
        float x = origin.x + i * 140.0f - g_off;
        if (x + 130 < origin.x || x > origin.x + ImGui::GetWindowWidth()) continue;
        ImU32 col = g_reel[i].color | 0xFF000000;
        dl->AddRectFilled({x, origin.y}, {x + 130, origin.y + 100}, col, 6.0f);
        dl->AddRect      ({x, origin.y}, {x + 130, origin.y + 100}, 0xFF000000, 6.0f, 0, 1.5f);
        dl->AddText      ({x + 6, origin.y + 78}, 0xFFFFFFFF, g_reel[i].name.c_str());
    }
    dl->PopClipRect();

    float cx = origin.x + ImGui::GetWindowWidth() * 0.5f;
    dl->AddLine({cx, origin.y - 6}, {cx, origin.y + 106}, 0xFFFFD700, 2.5f);

    ImGui::Dummy({0, 120});
    if (g_show) {
        ImU32 c = g_last.item.color | 0xFF000000;
        ImGui::PushStyleColor(ImGuiCol_Text, c);
        ImGui::Text("YOU UNBOXED:");
        ImGui::SetWindowFontScale(1.4f);
        ImGui::Text("%s%s", g_last.statTrak ? "StatTrak\u2122 " : "", g_last.item.name.c_str());
        ImGui::SetWindowFontScale(1.0f);
        ImGui::PopStyleColor();
        ImGui::Text("Rarity: %s", g_last.item.rarity.c_str());
        ImGui::Text("Wear:   %.4f", g_last.wear);
        ImGui::Text("Seed:   %d",   g_last.seed);
        ImGui::TextDisabled("Equipped via skinchanger.");
    }
    ImGui::End();
}