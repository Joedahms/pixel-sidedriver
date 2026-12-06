#include "Score.hpp"

#include <imgui.h>

#include "../GameState/GameState.hpp"
#include "../Systems/Player/Player.hpp"

void Score::draw(const GameState &gameState) {
    const entt::registry &registry = gameState.registry;

    ImGui::SetNextWindowPos({0, 0}, ImGuiCond_Always);
    ImGui::SetNextWindowSize({0, 0}, ImGuiCond_Always);

    constexpr ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar |
                                       ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove |
                                       ImGuiWindowFlags_NoScrollbar |
                                       ImGuiWindowFlags_NoSavedSettings |
                                       ImGuiWindowFlags_NoBringToFrontOnFocus;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, {8,8});

    ImGui::Begin("##Score", nullptr, flags);

    ImGui::Text("Score: %.0fu", Player::getDistanceMeters(registry));
    ImGui::Text("Best: %.0fu", gameState.saveGame.highScore);

    ImGui::End();
    ImGui::PopStyleVar(1);
}
