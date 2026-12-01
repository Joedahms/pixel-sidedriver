#include <memory>

#include "rlImGui.h"
#include "Game/Game.hpp"
#include "Game/TextureCache.hpp"
#include "Game/Constants/Constants.hpp"
#include "Game/Gui/GuiManager.hpp"
#include "Game/Gui/Menu/Loader/MainMenu.hpp"

auto main() -> int {
    ChangeDirectory(GetApplicationDirectory());
    SetConfigFlags(FLAG_WINDOW_HIGHDPI);
    InitWindow(Constants::defaultWindowSize.x,
               Constants::defaultWindowSize.y,
               "Raylib Starter 2D Top Down");
    //ToggleBorderlessWindowed();

    rlImGuiSetup(true);
    SetTargetFPS(Constants::fps);
    SetExitKey(KEY_NULL);

    GameState gameState;
    gameState.menuStack.push(std::make_unique<MainMenu>());

    while (!WindowShouldClose()) {
        if (gameState.status == GameStatus::Exiting) { break; }
        if (gameState.status == GameStatus::MainMenu) {
            BeginDrawing();
            ClearBackground(WHITE);
            rlImGuiBegin();
            GuiManager::draw(gameState);
            rlImGuiEnd();
            EndDrawing();
        }
        else {
            const auto game = std::make_unique<Game>(gameState);
            if (const GameStatus gameStatus = game->run(); gameStatus == GameStatus::Exiting) {
                break;
            }
        }
    }

    TextureCache::unloadAll();
    rlImGuiShutdown();
    CloseWindow();
    return 0;
}
