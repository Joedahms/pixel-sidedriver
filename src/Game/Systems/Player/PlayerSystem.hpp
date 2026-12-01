#pragma once
#include <entt/entity/registry.hpp>

#include "../../GameState/GameState.hpp"

struct GameState;

namespace PlayerSystem {
    void handleThrottle(entt::registry &registry);

    void handleBrake(entt::registry &registry);

    void checkGameOver(GameState &gameState);

    void restart(GameState& gameState);
}
