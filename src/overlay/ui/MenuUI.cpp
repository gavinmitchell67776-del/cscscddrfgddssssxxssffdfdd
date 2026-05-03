#include "MenuUI.hpp"
#include "Globals.hpp"
#include <imgui.h>

static int tab = 0;

void ui::DrawMenu() {
    ImGui::SetNextWindowSize({600, 700}, ImGuiCond_FirstUseEver);
    ImGui::Begin("CS2 Cheat - Predator", &cfg::menu_open, ImGuiWindowFlags_NoMove);
    
    // Debug info at top
    if (cfg::debug_mode) {
        ImGui::TextColored({0.0f, 1.0f, 0.0f, 1.0f}, "DEBUG: Enemies: %d | Shots: %d", 
                          cfg::debug_enemies, cfg::debug_shots);
        ImGui::Separator();
    }
    
    // Tabs
    if (ImGui::BeginTabBar("##CheatTabs")) {
        if (ImGui::BeginTabItem("Aim")) {
            ImGui::Checkbox("Aimbot##aim", &cfg::aim_enabled);
            ImGui::SameLine();
            ImGui::TextDisabled("(Mouse5 hold)");
            ImGui::SliderFloat("FOV##aim", &cfg::aim_fov, 5.0f, 400.0f);
            ImGui::SliderFloat("Smooth##aim", &cfg::aim_smooth, 1.0f, 20.0f);
            ImGui::Separator();
            ImGui::Checkbox("Triggerbot##trig", &cfg::trigger_enabled);
            ImGui::SameLine();
            ImGui::TextDisabled("(auto-fire on crosshair)");
            ImGui::EndTabItem();
        }
        
        if (ImGui::BeginTabItem("Visuals")) {
            ImGui::Checkbox("ESP##esp", &cfg::esp_enabled);
            ImGui::SameLine();
            ImGui::TextDisabled("(red boxes around enemies)");
            ImGui::EndTabItem();
        }
        
        if (ImGui::BeginTabItem("Movement")) {
            ImGui::Checkbox("Bhop##bhop", &cfg::bhop_enabled);
            ImGui::SameLine();
            ImGui::TextDisabled("(hold space)");
            ImGui::Checkbox("No Recoil##norecoil", &cfg::norecoil_enabled);
            ImGui::SameLine();
            ImGui::TextDisabled("(compensates recoil)");
            ImGui::EndTabItem();
        }
        
        if (ImGui::BeginTabItem("Skins")) {
            ImGui::Checkbox("Skinchanger##skins", &cfg::skinchanger_on);
            ImGui::SameLine();
            ImGui::TextDisabled("(applies custom skins)");
            ImGui::TextWrapped("Configure skins in Skinchanger.cpp");
            ImGui::EndTabItem();
        }
        
        if (ImGui::BeginTabItem("Cases")) {
            ImGui::TextWrapped("Open Cases via separate window");
            ImGui::EndTabItem();
        }
        
        if (ImGui::BeginTabItem("Debug")) {
            ImGui::Checkbox("Debug Mode##debug", &cfg::debug_mode);
            ImGui::Text("Enemies detected: %d", cfg::debug_enemies);
            ImGui::Text("Shots fired: %d", cfg::debug_shots);
            ImGui::Text("Screen: %d x %d", cfg::screen_w, cfg::screen_h);
            ImGui::EndTabItem();
        }
        
        ImGui::EndTabBar();
    }
    
    ImGui::Separator();
    if (ImGui::Button("Unload Cheat", {ImGui::GetContentRegionAvail().x, 40})) {
        cfg::unloading = true;
    }
    
    ImGui::End();
}