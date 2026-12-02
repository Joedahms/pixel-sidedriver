#include "MainMenu.hpp"

#include <filesystem>
#include <imgui.h>

#include "LoadGame.hpp"
#include "NewGame.hpp"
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
    std::vector<std::filesystem::path> saves = getDirectoriesAt(saveDirectory);
    if (!saves.empty()) { continueEnabled = true; }
}

void MainMenu::draw(GameState &gameState) {
    ImGuiIO &io        = ImGui::GetIO();
    io.FontGlobalScale = 1.5f;

    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(io.DisplaySize);

    constexpr ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                                       ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar |
                                       ImGuiWindowFlags_NoSavedSettings |
                                       ImGuiWindowFlags_NoBringToFrontOnFocus;

    ImGui::Begin("MainMenu", nullptr, flags);
    const ImVec2 windowSize = ImGui::GetWindowSize();

    constexpr int numButtons  = 4;
    const float   totalHeight = buttonSize.y * numButtons + buttonSpacing * (numButtons - 1);
    const float   startY      = (windowSize.y - totalHeight) / 2.0f;

    ImGui::SetCursorPos(ImVec2((windowSize.x - buttonSize.x) / 2.0f, startY));

    ImGui::BeginGroup();

    drawContinueButton(windowSize, gameState);

    drawButtonSpacing(windowSize);

    if (ImGui::Button("New Game", buttonSize)) {
        MenuStack::clearAndPush<NewGame>(gameState);
    }

    drawButtonSpacing(windowSize);

    if (ImGui::Button("Load Game", buttonSize)) {
        gameState.menuStack.push(std::make_unique<LoadGame>());
    }

    drawButtonSpacing(windowSize);

    if (ImGui::Button("Quit", buttonSize)) { gameState.status = GameStatus::Exiting; }

    ImGui::EndGroup();
    ImGui::End();
}

void MainMenu::drawContinueButton(const ImVec2 windowSize, GameState &gameState) const {
    if (!continueEnabled) { ImGui::BeginDisabled(); }

    drawButtonSpacing(windowSize);

    if (ImGui::Button("Continue", buttonSize)) {
        MenuStack::clear(gameState);
        gameState.status = GameStatus::Playing;

        std::string home = std::getenv("HOME");

        const std::string saveDirectoy =
                std::string(std::getenv("HOME")) + "/.local/share/PixelSideDriver/";

        std::string newestSaveTimestamp;
        std::string newestSave;

        std::vector<std::filesystem::path> saves = getDirectoriesAt(saveDirectoy);
        for (const auto &save: saves) {
            MenuData menuData = Loader::loadMenuData(save.generic_string() + "/menuData.json");
            if (menuData.timeStamp > newestSaveTimestamp) {
                newestSaveTimestamp = menuData.timeStamp;
                newestSave = save.filename().generic_string();
            }
        }

        gameState.saveGame =
                Loader::loadSaveGame(saveDirectoy + newestSave + "/" + newestSave + ".json");
        gameState.menuData = Loader::loadMenuData(saveDirectoy + newestSave + "/menuData.json");
    }

    if (!continueEnabled) { ImGui::EndDisabled(); }
}

void MainMenu::drawButtonSpacing(const ImVec2 windowSize) const {
    ImGui::SetCursorPosX((windowSize.x - buttonSize.x) / 2.0f);
    ImGui::Dummy(ImVec2(0, buttonSpacing));
    ImGui::SetCursorPosX((windowSize.x - buttonSize.x) / 2.0f);
}
