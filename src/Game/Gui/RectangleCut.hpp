#pragma once
#include <string>

#include "raylib.h"

/**
 * https://halt.software/dead-simple-layouts/
 */

enum RectangleCutSide {
    RectCut_Left,
    RectCut_Right,
    RectCut_Top,
    RectCut_Bottom,
};

namespace RectangleCut {
    Rectangle cut(Rectangle &rectangle, RectangleCutSide side, float amountPixels);

    bool button(Rectangle &        rectangle,
                RectangleCutSide   side,
                const std::string &label,
                int                fontSize);

    void text(Rectangle &rectangle, RectangleCutSide side, const std::string &text, int fontSize);
}
