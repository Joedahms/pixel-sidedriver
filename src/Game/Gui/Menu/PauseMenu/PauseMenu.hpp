#pragma once

#include "../../../GameState/GameState.hpp"

struct PauseMenu : Menu {
    void draw(GameState &gameState) override;
};
