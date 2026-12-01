#pragma once
#include "MenuData.hpp"
#include "SaveGame.hpp"

namespace Loader {
    void save(const SaveGame &saveGame, MenuData& menuData);
    SaveGame loadSaveGame(const std::string& path);
    MenuData loadMenuData(const std::string& path);
}
