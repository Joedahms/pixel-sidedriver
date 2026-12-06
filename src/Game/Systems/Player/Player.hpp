#pragma once
#include <entt/entity/registry.hpp>

#include "../../GameState/GameState.hpp"

struct GameState;

namespace Player {
    void handleThrottle(entt::registry &registry);

    void handleBrake(entt::registry &registry);

    float getDistanceMeters(const entt::registry &registry);

    void checkGameOver(GameState &gameState);

    void restart(GameState& gameState);
}
