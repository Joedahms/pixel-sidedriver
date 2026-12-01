#pragma once
#include "GameState.hpp"

namespace MenuStack {
    void pop(GameState &gameState);

    void clear(GameState &gameState);

    template<typename T> void clearAndPush(GameState &gameState) {
        gameState.pendingMenuAction = [](GameState &gs) {
            while (!gs.menuStack.empty()) { gs.menuStack.pop(); }
            gs.menuStack.push(std::make_unique<T>());
        };
    }
}
