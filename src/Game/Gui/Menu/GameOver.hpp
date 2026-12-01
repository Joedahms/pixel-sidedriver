#pragma once
#include "Menu.hpp"

struct GameOver : Menu {
    void draw(GameState &gameState) override;
};
