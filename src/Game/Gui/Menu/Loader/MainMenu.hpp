#pragma once

#include <imgui.h>

#include "../Menu.hpp"

struct MainMenu : Menu {

    bool continueEnabled = false;

    float buttonSpacing = 10.0f;
    ImVec2 buttonSize = {200.0f, 40.0f};

    MainMenu();
    void draw(GameState &gameState) override;

    void drawContinueButton(ImVec2 windowSize, GameState& gameState) const;
    void drawButtonSpacing(ImVec2 windowSize) const;
};
