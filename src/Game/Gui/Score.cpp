#include "Score.hpp"

#include <imgui.h>

#include "raylib.h"
#include "RectangleCut.hpp"
#include "../GameState/GameState.hpp"
#include "../Systems/Player/Player.hpp"

void Score::draw(const GameState &gameState) {
    const entt::registry &registry = gameState.registry;

    const std::string distanceMeters =
            std::to_string(static_cast<int>(std::floor(Player::getDistanceMeters(registry))));
    const std::string highScoreMeters =
            std::to_string(static_cast<int>(std::floor(gameState.saveGame.highScore)));

    constexpr int fontSize       = 30;
    Rectangle scoreRectangle = {
        .x     = 0,
        .y     = 0,
        .width = static_cast<float>(std::fmax(MeasureText(distanceMeters.c_str(), fontSize),
                                             MeasureText(highScoreMeters.c_str(), fontSize))),
        .height = static_cast<float>(fontSize * 2 + 10)
    };

    RectangleCut::text(scoreRectangle, RectCut_Top, distanceMeters, fontSize);
    RectangleCut::cut(scoreRectangle, RectCut_Top, 10);
    RectangleCut::text(scoreRectangle, RectCut_Top, highScoreMeters, fontSize);
}
