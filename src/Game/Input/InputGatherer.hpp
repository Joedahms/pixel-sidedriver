#pragma once

#include "InputBindings.hpp"
#include "../GameState/GameState.hpp"

struct InputGatherer {
    InputBindings inputBindings;

    void checkKeys(GameState &gameState) const;

    static void checkMouseWheel(GameState &gameState);
};
