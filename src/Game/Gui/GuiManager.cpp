#include "GuiManager.hpp"

#include "GasGauge.hpp"
#include "Score.hpp"
#include "Units.hpp"

GuiManager::GuiManager(entt::registry &) {}

void GuiManager::draw(GameState &gameState) {
    std::stack<std::unique_ptr<Menu> > &menuStack = gameState.menuStack;
    if (menuStack.empty()) {
        GasGauge::draw(gameState.registry);
        Score::draw(gameState);
        Units::draw(gameState);
        return;
    }
    menuStack.top()->draw(gameState);
    if (gameState.pendingMenuAction) {
        const auto action           = std::move(gameState.pendingMenuAction);
        gameState.pendingMenuAction = nullptr;
        action(gameState);
    }
}
