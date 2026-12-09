#include "MainMenu.hpp"

#include <filesystem>
#include <imgui.h>
#include <iostream>

#include "LoadGame.hpp"
#include "NewGame.hpp"
#include "raylib.h"
#include "../../RectangleCut.hpp"
#include "../../../GameState/GameState.hpp"
#include "../../../GameState/MenuStack.hpp"
#include "../../../SaveGame/Loader.hpp"

namespace {
    std::vector<std::filesystem::path> getDirectoriesAt(const std::filesystem::path &path) {
        std::vector<std::filesystem::path> directories;
        for (const auto &entry: std::filesystem::directory_iterator(path)) {
            if (entry.is_directory()) { directories.push_back(entry.path()); }
        }
        return directories;
    }
}

MainMenu::MainMenu() {
    const std::string saveDirectory = std::string(std::getenv("HOME")) +
                                      "/.local/share/PixelSideDriver/";
    std::filesystem::create_directories(saveDirectory);
    const std::vector<std::filesystem::path> saves = getDirectoriesAt(saveDirectory);
    if (!saves.empty()) { continueEnabled = true; }
}

namespace {
    void handleContinue(GameState& gameState) {
        MenuStack::clear(gameState);
        gameState.status = GameStatus::Playing;

        std::string home = std::getenv("HOME");

        const std::string saveDirectory =
                std::string(std::getenv("HOME")) + "/.local/share/PixelSideDriver/";

        std::string newestSaveTimestamp;
        std::string newestSave;

        std::vector<std::filesystem::path> saves = getDirectoriesAt(saveDirectory);
        for (const auto &save: saves) {
            MenuData menuData = Loader::loadMenuData(save.generic_string() + "/menuData.json");
            if (menuData.timeStamp > newestSaveTimestamp) {
                newestSaveTimestamp = menuData.timeStamp;
                newestSave          = save.filename().generic_string();
            }
        }

        gameState.saveGame =
                Loader::loadSaveGame(saveDirectory + newestSave + "/" + newestSave + ".json");
        gameState.menuData = Loader::loadMenuData(saveDirectory + newestSave + "/menuData.json");
    }
}

void MainMenu::draw(GameState &gameState) {
    const Rectangle screenRectangle = {
        .x      = 0,
        .y      = 0,
        .width  = static_cast<float>(GetScreenWidth()),
        .height = static_cast<float>(GetScreenHeight())
    };

    constexpr int numButtons  = 4;
    const float   totalHeight = buttonSize.y * numButtons + buttonSpacing * (numButtons - 1);
    const float   startY      = (screenRectangle.height - totalHeight) / 2.0f;

    Rectangle layoutRectangle = {
        .x      = (screenRectangle.width - buttonSize.x) / 2,
        .y      = startY,
        .width  = buttonSize.x,
        .height = screenRectangle.height - startY
    };

    if (RectangleCut::button(layoutRectangle, RectCut_Top, "Continue", 30)) {
        handleContinue(gameState);
    }
    RectangleCut::cut(layoutRectangle, RectCut_Top, buttonSpacing);
    if (RectangleCut::button(layoutRectangle, RectCut_Top, "New Game", 30)) {
        MenuStack::clearAndPush<NewGame>(gameState);
    }
    RectangleCut::cut(layoutRectangle, RectCut_Top, buttonSpacing);
    if (RectangleCut::button(layoutRectangle, RectCut_Top, "Load Game", 30)) {
        gameState.menuStack.push(std::make_unique<LoadGame>());
    }
    RectangleCut::cut(layoutRectangle, RectCut_Top, buttonSpacing);
    if (RectangleCut::button(layoutRectangle, RectCut_Top, "Quit", 30)) {
        gameState.status = GameStatus::Exiting;
    }
}
