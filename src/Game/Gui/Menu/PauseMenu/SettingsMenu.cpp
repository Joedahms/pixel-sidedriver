#include "SettingsMenu.hpp"

#include <imgui.h>

#include "InputBindingsMenu.hpp"
#include "raylib.h"
#include "../../RectangleCut.hpp"
#include "../../../GameState/MenuStack.hpp"

struct MainMenu;

void SettingsMenu::draw(GameState &gameState) {
    constexpr Vector2 buttonSize    = {.x = 350.0f, .y = 40.0f};
    constexpr float   buttonSpacing = 10.0f;

    const Rectangle screenRectangle = {
        .x      = 0,
        .y      = 0,
        .width  = static_cast<float>(GetScreenWidth()),
        .height = static_cast<float>(GetScreenHeight())
    };

    constexpr int   numButtons  = 2;
    constexpr float totalHeight = buttonSize.y * numButtons + buttonSpacing * (numButtons - 1);
    const float     startY      = (screenRectangle.height - totalHeight) / 2.0f;

    Rectangle layoutRectangle = {
        .x      = (screenRectangle.width - buttonSize.x) / 2,
        .y      = startY,
        .width  = buttonSize.x,
        .height = screenRectangle.height - startY
    };

    DrawRectangleRec(screenRectangle, Fade(BLACK, 0.6f));
    if (RectangleCut::button(layoutRectangle, RectCut_Top, "Modify Input Bindings", 30)) {
        gameState.menuStack.push(std::make_unique<InputBindingsMenu>());
    }
    RectangleCut::cut(layoutRectangle, RectCut_Top, buttonSpacing);
    if (RectangleCut::button(layoutRectangle, RectCut_Top, "Back", 30)) {
        MenuStack::pop(gameState);
    }
}
