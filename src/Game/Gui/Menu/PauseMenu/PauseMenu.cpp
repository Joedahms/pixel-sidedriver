#include "PauseMenu.hpp"

#include "SettingsMenu.hpp"
#include "../../RectangleCut.hpp"
#include "../../../GameState/MenuStack.hpp"
#include "../Loader/MainMenu.hpp"

void PauseMenu::draw(GameState &gameState) {
    constexpr Vector2 buttonSize    = {.x = 300.0f, .y = 40.0f};
    constexpr float   buttonSpacing = 10.0f;

    const Rectangle screenRectangle = {
        .x      = 0,
        .y      = 0,
        .width  = static_cast<float>(GetScreenWidth()),
        .height = static_cast<float>(GetScreenHeight())
    };

    constexpr int   numButtons  = 4;
    constexpr float totalHeight = buttonSize.y * numButtons + buttonSpacing * (numButtons - 1);
    const float     startY      = (screenRectangle.height - totalHeight) / 2.0f;

    Rectangle layoutRectangle = {
        .x      = (screenRectangle.width - buttonSize.x) / 2,
        .y      = startY,
        .width  = buttonSize.x,
        .height = screenRectangle.height - startY
    };

    DrawRectangleRec(screenRectangle, Fade(BLACK, 0.6f));
    if (RectangleCut::button(layoutRectangle, RectCut_Top, "Resume", 30)) {
        gameState.menuStack.pop();
    }
    RectangleCut::cut(layoutRectangle, RectCut_Top, buttonSpacing);
    if (RectangleCut::button(layoutRectangle, RectCut_Top, "Settings", 30)) {
        gameState.menuStack.push(std::make_unique<SettingsMenu>());
    }
    RectangleCut::cut(layoutRectangle, RectCut_Top, buttonSpacing);
    if (RectangleCut::button(layoutRectangle, RectCut_Top, "Exit to Main Menu", 30)) {
        MenuStack::clearAndPush<MainMenu>(gameState);
        gameState.status = GameStatus::MainMenu;
    }
    RectangleCut::cut(layoutRectangle, RectCut_Top, buttonSpacing);
    if (RectangleCut::button(layoutRectangle, RectCut_Top, "Exit", 30)) {
        gameState.status = GameStatus::Exiting;
    }
}
