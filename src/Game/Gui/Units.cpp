#include <imgui.h>

#include "Units.hpp"
#include "../GameState/GameState.hpp"

void Units::draw(const GameState &gameState) {
    const float screenWidth = ImGui::GetIO().DisplaySize.x;

    ImGui::SetNextWindowPos({screenWidth * 0.5f, 0}, ImGuiCond_Always, {0.5f, 0.0f});
    ImGui::SetNextWindowSize({0, 0}, ImGuiCond_Always);

    constexpr ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar |
                                       ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove |
                                       ImGuiWindowFlags_NoScrollbar |
                                       ImGuiWindowFlags_NoSavedSettings |
                                       ImGuiWindowFlags_NoBringToFrontOnFocus;

    constexpr ImVec2 padding = {8, 8};
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, padding);

    ImGui::Begin("##Units", nullptr, flags);

    ImGui::Text("%.0fu", gameState.saveGame.units);

    ImGui::End();
    ImGui::PopStyleVar(1);
}