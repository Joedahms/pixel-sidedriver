#include <fstream>
#include <chrono>
#include <nlohmann/json.hpp>

#include "Loader.hpp"

#include <format>

#include "MenuData.hpp"

namespace Loader {
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(SaveGame, name, highScore)
    NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(MenuData, timeStamp, name)

    void save(const SaveGame &saveGame, MenuData &menuData) {
        const std::string name         = saveGame.name;
        const std::string saveDirectoy =
                std::string(std::getenv("HOME")) + "/.local/share/PixelSideDriver/";
        std::filesystem::create_directory(saveDirectoy + name);

        nlohmann::json saveGameJson;
        to_json(saveGameJson, saveGame);
        std::ofstream saveGameFile(saveDirectoy + name + "/" + name + ".json");
        saveGameFile << saveGameJson.dump(4);

        auto now = std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());
        menuData.timeStamp = std::format("{:%Y-%m-%d %H:%M:%S}", now);
        nlohmann::json menuDataJson;
        to_json(menuDataJson, menuData);
        std::ofstream menuDataFile(saveDirectoy + name + "/" + "menuData" + ".json");
        menuDataFile << menuDataJson.dump(4);
    }

    SaveGame loadSaveGame(const std::string &path) {
        std::string home = std::getenv("HOME");

        std::ifstream file(path);

        nlohmann::json json = nlohmann::json::parse(file);
        SaveGame       saveGame;
        from_json(json, saveGame);
        return saveGame;
    }

    MenuData loadMenuData(const std::string &path) {
        std::string home = std::getenv("HOME");

        std::ifstream file(path);

        nlohmann::json json = nlohmann::json::parse(file);
        MenuData       menuData;
        from_json(json, menuData);
        return menuData;
    }
}
