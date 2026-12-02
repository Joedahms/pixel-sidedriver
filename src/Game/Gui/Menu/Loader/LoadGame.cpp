#include "LoadGame.hpp"

#include <filesystem>
#include <imgui.h>
#include <string>
#include <vector>

#include "../../../GameState/GameState.hpp"
#include "../../../GameState/MenuStack.hpp"
#include "../../../SaveGame/Loader.hpp"
#include "../../../SaveGame/MenuData.hpp"

namespace {
    std::vector<std::filesystem::path> getDirectoriesAt(const std::filesystem::path &path) {
        std::vector<std::filesystem::path> directories;
        for (const auto &entry: std::filesystem::directory_iterator(path)) {
            if (entry.is_directory()) { directories.push_back(entry.path()); }
        }
        return directories;
    }

    void handleSaveButtonPressed(GameState &gameState, const std::filesystem::path &save) {
        gameState.saveGame = Loader::loadSaveGame(save.generic_string() + "/" + save.filename().
                                                  generic_string() + ".json");
        gameState.menuData = Loader::loadMenuData(save.generic_string() + "/menuData.json");

        MenuStack::clear(gameState);
        gameState.status = GameStatus::Playing;
    }

    void drawButtonText(const ImVec2 start, const ImVec2 buttonSize, const std::string &savePath) {
        ImDrawList *drawList  = ImGui::GetWindowDrawList();
        const ImU32 textColor = ImGui::GetColorU32(ImGuiCol_Text);
        const float textY     = start.y + (buttonSize.y - ImGui::GetTextLineHeight()) * 0.5f;

        const float    pad      = ImGui::GetStyle().FramePadding.x;
        const MenuData menuData = Loader::loadMenuData(savePath + "/menuData.json");
        drawList->AddText(ImVec2(start.x + pad, textY), textColor, menuData.name.c_str());

        const float timeWidth = ImGui::CalcTextSize(menuData.timeStamp.c_str()).x;
        drawList->AddText(ImVec2(start.x + buttonSize.x - pad - timeWidth, textY),
                          textColor,
                          menuData.timeStamp.c_str());
    }
}

LoadGame::LoadGame() {
    saves = getDirectoriesAt(std::string(std::getenv("HOME")) + "/.local/share/PixelSideDriver/");
}

void LoadGame::draw(GameState &gameState) {
    ImGuiIO &io        = ImGui::GetIO();
    io.FontGlobalScale = 1.5f;

    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(io.DisplaySize);

    constexpr ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                                       ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar |
                                       ImGuiWindowFlags_NoSavedSettings |
                                       ImGuiWindowFlags_NoBringToFrontOnFocus;

    ImGui::Begin("LoadGame", nullptr, flags);

    ImGui::BeginChild("SaveList", ImVec2(0, -60), ImGuiChildFlags_Borders);
    for (const auto &save: saves) {
        ImGui::PushID(save.c_str());

        const ImVec2 buttonSize = {ImGui::GetContentRegionAvail().x, ImGui::GetFrameHeight()};
        const ImVec2 start      = ImGui::GetCursorScreenPos();
        if (ImGui::Button("##saveGame", buttonSize)) { handleSaveButtonPressed(gameState, save); }
        drawButtonText(start, buttonSize, save.generic_string());

        ImGui::PopID();
    }
    ImGui::EndChild();

    if (ImGui::Button("Back")) { MenuStack::pop(gameState); }

    ImGui::End();
}
