#include "GasGauge.hpp"

#include <iostream>

#include "raylib.h"
#include "../Components/GasTank.hpp"

void GasGauge::draw(entt::registry &registry) {
    constexpr Vector2 gasGaugeSize = {.x = 100, .y = 50};
    const auto        screenWidth  = static_cast<float>(GetScreenWidth());

    const Rectangle gasGaugeOuter = {
        .x      = screenWidth - gasGaugeSize.x,
        .y      = 0,
        .width  = gasGaugeSize.x,
        .height = gasGaugeSize.y
    };

    const entt::entity player        = registry.ctx().get<entt::entity>();
    const GasTank &    gasTank       = registry.get<GasTank>(player);
    const Rectangle    gasGaugeInner = {
        .x      = screenWidth - gasGaugeSize.x + 5,
        .y      = 5,
        .width  = (gasGaugeSize.x - 10) * gasTank.fillPercent,
        .height = gasGaugeSize.y - 10
    };

    DrawRectangleRec(gasGaugeOuter, GREEN);
    DrawRectangleRec(gasGaugeInner, RED);
}
