#pragma once

#include <functional>
#include <memory>
#include <stack>
#include <string>
#include <entt/entt.hpp>

#include "../GameStatus.hpp"
#include "../Gui/Menu/Menu.hpp"
#include "../SaveGame/MenuData.hpp"
#include "../SaveGame/SaveGame.hpp"

struct GameState {
    entt::basic_registry<> registry;
    GameStatus             status = GameStatus::MainMenu;
    std::string            saveGameFilePath;

    bool drawDebugOverlay = false;

    /**
     * Don't want to pop a menu off the stack until it has finished drawing.
     */
    std::function<void(GameState &)>   pendingMenuAction;
    std::stack<std::unique_ptr<Menu> > menuStack;

    SaveGame saveGame;
    MenuData menuData;

    float runFurthestDistance = 0;
};
