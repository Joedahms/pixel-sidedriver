#include "InputBindingsMenu.hpp"

#include "raylib.h"
#include "../../RectangleCut.hpp"
#include "../../../GameState/MenuStack.hpp"
#include "../../../Input/InputGatherer.hpp"
#include "../../../Input/InputNames.hpp"

void InputBindingsMenu::draw(GameState &gameState) {
    auto &     bindings = gameState.registry.ctx().get<InputGatherer>().inputBindings.bindings;
    static int capturingIndex = -1;

    constexpr int   fontSize        = 30;
    constexpr float padding         = 8.0f;
    constexpr float spacing         = 10.0f;
    constexpr float separatorHeight = 1.0f;

    const Rectangle screenRectangle = {
        .x      = 0,
        .y      = 0,
        .width  = static_cast<float>(GetScreenWidth()),
        .height = static_cast<float>(GetScreenHeight())
    };

    Rectangle layoutRectangle = {
        .x      = screenRectangle.x + padding,
        .y      = screenRectangle.y + padding,
        .width  = screenRectangle.width - padding * 2,
        .height = screenRectangle.height - padding * 2
    };

    DrawRectangleRec(screenRectangle, Fade(BLACK, 0.6f));

    Rectangle titleRow = RectangleCut::cut(layoutRectangle, RectCut_Top, fontSize);
    RectangleCut::text(titleRow, RectCut_Left, "Input Bindings", fontSize);

    RectangleCut::cut(layoutRectangle, RectCut_Top, spacing / 2);
    const Rectangle separator = RectangleCut::cut(layoutRectangle, RectCut_Top, separatorHeight);
    DrawRectangleRec(separator, GRAY);
    RectangleCut::cut(layoutRectangle, RectCut_Top, spacing / 2);

    for (int bindingIndex = 0; bindingIndex < bindings.size(); ++bindingIndex) {
        Rectangle row = RectangleCut::cut(layoutRectangle, RectCut_Top, fontSize);

        Rectangle nameCell = RectangleCut::cut(row, RectCut_Left, row.width / 2);
        RectangleCut::text(nameCell,
                           RectCut_Left,
                           toString(bindings[bindingIndex].actionName),
                           fontSize);

        Rectangle         buttonCell = RectangleCut::cut(row, RectCut_Left, 200.0f);
        const std::string label      = capturingIndex == bindingIndex
                                           ? "Press a key..."
                                           : bindings[bindingIndex].keyName;
        if (RectangleCut::button(buttonCell, RectCut_Top, label, fontSize)) {
            capturingIndex = bindingIndex;
        }

        RectangleCut::cut(layoutRectangle, RectCut_Top, spacing);
    }

    if (capturingIndex >= 0) {
        if (const int key = GetKeyPressed(); key != 0) {
            bindings[capturingIndex].keyCode = key;
            bindings[capturingIndex].keyName = getKeyName(key);
            capturingIndex                   = -1;
        }
    }

    Rectangle backRow = RectangleCut::cut(layoutRectangle, RectCut_Top, fontSize);
    if (RectangleCut::button(backRow, RectCut_Left, "Back", fontSize)) {
        MenuStack::pop(gameState);
    }
}
