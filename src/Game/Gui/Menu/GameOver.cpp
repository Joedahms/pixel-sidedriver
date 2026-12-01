#include "GameOver.hpp"

#include <imgui.h>

#include "../../GameState/MenuStack.hpp"
#include "../../Systems/Player/PlayerSystem.hpp"
#include "Loader/MainMenu.hpp"

void GameOver::draw(GameState &gameState) {
    const ImGuiIO &io = ImGui::GetIO();

    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(io.DisplaySize);

    constexpr ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                                       ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar |
                                       ImGuiWindowFlags_NoSavedSettings |
                                       ImGuiWindowFlags_NoBringToFrontOnFocus;

    ImGui::Begin("GameOver", nullptr, flags);

    const ImVec2     windowSize = ImGui::GetWindowSize();
    constexpr ImVec2 buttonSize = {200.0f, 40.0f};
    constexpr float  spacing    = 10.0f;
    constexpr int    numButtons = 3;

    constexpr float totalHeight = buttonSize.y * numButtons + spacing * (numButtons - 1);
    const float     startY      = (windowSize.y - totalHeight) / 2.0f;

    ImGui::SetCursorPos(ImVec2((windowSize.x - buttonSize.x) / 2.0f, startY));
    ImGui::SetNextItemWidth(buttonSize.x);

    if (ImGui::Button("Restart", buttonSize)) {
        MenuStack::pop(gameState);
        PlayerSystem::restart(gameState);
    }

    ImGui::SetCursorPosX(windowSize.x - buttonSize.x / 2.0f);
    ImGui::Dummy(ImVec2(0, spacing));
    ImGui::SetCursorPosX((windowSize.x - buttonSize.x) / 2.0f);

    if (ImGui::Button("Main Menu", buttonSize)) {
        MenuStack::clearAndPush<MainMenu>(gameState);
        gameState.status = GameStatus::MainMenu;
    }

    ImGui::SetCursorPosX(windowSize.x - buttonSize.x / 2.0f);
    ImGui::Dummy(ImVec2(0, spacing));
    ImGui::SetCursorPosX((windowSize.x - buttonSize.x) / 2.0f);

    if (ImGui::Button("Quit", buttonSize)) {
        gameState.status = GameStatus::Exiting;
    }

    ImGui::End();
}
