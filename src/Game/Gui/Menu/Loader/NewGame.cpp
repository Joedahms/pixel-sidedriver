#include "NewGame.hpp"

#include <imgui.h>

#include "../../../GameState/GameState.hpp"
#include "../../../GameState/MenuStack.hpp"
#include "../../../SaveGame/Loader.hpp"

void NewGame::draw(GameState &gameState) {
    ImGuiIO &io        = ImGui::GetIO();
    io.FontGlobalScale = 1.5f;

    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(io.DisplaySize);

    constexpr ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                                       ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar |
                                       ImGuiWindowFlags_NoSavedSettings |
                                       ImGuiWindowFlags_NoBringToFrontOnFocus;

    ImGui::Begin("NewGame", nullptr, flags);

    const ImVec2     windowSize = ImGui::GetWindowSize();
    constexpr ImVec2 buttonSize = {200.0f, 40.0f};
    constexpr float  spacing    = 10.0f;
    constexpr int    numButtons = 3;

    constexpr float totalHeight = buttonSize.y * numButtons + spacing * (numButtons - 1);
    const float     startY      = (windowSize.y - totalHeight) / 2.0f;

    ImGui::SetCursorPos(ImVec2((windowSize.x - buttonSize.x) / 2.0f, startY));
    ImGui::SetNextItemWidth(buttonSize.x);
    const bool enter = ImGui::InputTextWithHint("##name",
                                                "Save Name",
                                                nameBuffer,
                                                sizeof(nameBuffer),
                                                ImGuiInputTextFlags_EnterReturnsTrue);

    ImGui::SetCursorPosX(windowSize.x - buttonSize.x / 2.0f);
    ImGui::Dummy(ImVec2(0, spacing));
    ImGui::SetCursorPosX((windowSize.x - buttonSize.x) / 2.0f);

    const bool ok = ImGui::Button("OK", buttonSize);

    if ((ok || enter) && nameBuffer[0] != '\0') {
        gameState.saveGame = {};
        gameState.menuData = {};

        gameState.saveGame.name = nameBuffer;
        gameState.menuData.name = nameBuffer;

        Loader::save(gameState.saveGame, gameState.menuData);

        gameState.status = GameStatus::Playing;
        MenuStack::clear(gameState);
    }

    ImGui::End();
}
