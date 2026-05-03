#include "SkinUI.hpp"
#include "Globals.hpp"
#include "Skinchanger.hpp"
#include "WeaponDefs.hpp"
#include "PaintKits.hpp"
#include <imgui.h>

void ui::DrawSkin() {
    ImGui::SetNextWindowSize({560, 420}, ImGuiCond_FirstUseEver);
    ImGui::Begin("Skin Loadout");
    ImGui::Checkbox("Skinchanger Active", &cfg::skinchanger_on);
    ImGui::Separator();

    int eraseIdx = -1;
    for (size_t i = 0; i < skinchanger::loadout.size(); ++i) {
        auto& s = skinchanger::loadout[i];
        ImGui::PushID((int)i);

        auto wIt = kWeaponDefs.find(s.weaponDefIndex);
        auto pIt = kPaintKits.find(s.paintKit);
        ImGui::Text("%s | %s",
            wIt != kWeaponDefs.end() ? wIt->second.c_str() : "def?",
            pIt != kPaintKits.end()  ? pIt->second.c_str()  : "kit?");

        ImGui::InputInt("Def Idx",  &s.weaponDefIndex);
        ImGui::InputInt("Paint Kit",&s.paintKit);
        ImGui::SliderFloat("Wear",  &s.wear, 0.0f, 1.0f, "%.4f");
        ImGui::InputInt("Seed",     &s.seed);
        ImGui::InputInt("StatTrak (-1=off)", &s.statTrak);

        char buf[32]; std::strncpy(buf, s.nameTag.c_str(), sizeof(buf));
        if (ImGui::InputText("Name Tag", buf, sizeof(buf))) s.nameTag = buf;

        if (ImGui::Button("Remove")) eraseIdx = (int)i;
        ImGui::Separator();
        ImGui::PopID();
    }
    if (eraseIdx >= 0) skinchanger::loadout.erase(skinchanger::loadout.begin() + eraseIdx);

    if (ImGui::Button("Add Empty Slot")) skinchanger::loadout.push_back({7, 0, 0.0f, 0, -1, ""});
    ImGui::End();
}