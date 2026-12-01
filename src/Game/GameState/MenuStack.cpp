#include "MenuStack.hpp"

namespace MenuStack {
    void pop(GameState &gameState) {
        gameState.pendingMenuAction = [](GameState &gs) { gs.menuStack.pop(); };
    }

    void clear(GameState &gameState) {
        gameState.pendingMenuAction = [](GameState &gs) {
            while (!gs.menuStack.empty()) { gs.menuStack.pop(); }
        };
    }

}
