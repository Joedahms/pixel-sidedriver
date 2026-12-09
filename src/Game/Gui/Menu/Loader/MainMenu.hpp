#pragma once

#include "raylib.h"
#include "../Menu.hpp"

struct MainMenu : Menu {
    bool          continueEnabled = false;
    const float   buttonSpacing   = 10.0f;
    const Vector2 buttonSize      = {.x = 200.0f, .y = 40.0f};

    MainMenu();

    void draw(GameState &gameState) override;
};
