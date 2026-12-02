#pragma once

#include <filesystem>
#include <vector>

#include "../Menu.hpp"

struct LoadGame : Menu {

    std::vector<std::filesystem::path> saves;

    LoadGame();
    void draw(GameState& gameState) override;
};
