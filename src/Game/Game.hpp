#pragma once

#include <box2d/box2d.h>

#include "GameState/GameState.hpp"

class Game {
public:
    explicit Game(GameState &state);
    ~Game();

    [[nodiscard]] auto run() const -> GameStatus;

private:
    GameState &gameState;
};