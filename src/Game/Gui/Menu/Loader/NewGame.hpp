#pragma once

#include <imgui.h>

#include "../Menu.hpp"

struct NewGame : Menu {
    char nameBuffer[64] = "";

    void draw(GameState &gameState) override;
};
