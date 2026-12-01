#pragma once

#include <box2d/box2d.h>

#include "GameState/GameState.hpp"

class Game {
public:
    explicit Game(GameState &state);
    ~Game();

    auto run() const -> GameStatus;

private:
    GameState &gameState;

    const float initialZoom = 0.5f;

    void updateTime() const;

    void update() const;

    void draw() const;

    void setupCamera() const;

    void setupNewGame() const;

    static void setupPlayer(entt::registry& registry, b2WorldId worldId);
};