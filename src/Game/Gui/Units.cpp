#include <imgui.h>

#include "Units.hpp"

#include "raylib.h"
#include "RectangleCut.hpp"
#include "../GameState/GameState.hpp"

void Units::draw(const GameState &gameState) {
    const int screenWidth = GetScreenWidth();

    const std::string units =
            std::to_string(static_cast<int>(std::floor(gameState.saveGame.units)));

    constexpr int fontSize       = 30;
    Rectangle     unitsRectangle = {
        .x      = static_cast<float>(screenWidth / 2 - MeasureText(units.c_str(), fontSize) / 2),
        .y      = 0,
        .width  = static_cast<float>(MeasureText(units.c_str(), fontSize)),
        .height = static_cast<float>(fontSize)
    };

    RectangleCut::text(unitsRectangle, RectCut_Top, units, fontSize);
}
