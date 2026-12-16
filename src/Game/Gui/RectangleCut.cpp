#include <cmath>

#include "RectangleCut.hpp"

namespace {
    Rectangle cutLeft(Rectangle &rectangle, float amountPixels) {
        amountPixels        = std::fminf(amountPixels, rectangle.width);
        const Rectangle out = {
            .x      = rectangle.x,
            .y      = rectangle.y,
            .width  = amountPixels,
            .height = rectangle.height
        };
        rectangle.x     += amountPixels;
        rectangle.width -= amountPixels;
        return out;
    }

    Rectangle cutRight(Rectangle &rectangle, float amountPixels) {
        amountPixels    = std::fminf(amountPixels, rectangle.width);
        rectangle.width -= amountPixels;
        return {
            .x      = rectangle.x + amountPixels,
            .y      = rectangle.y,
            .width  = amountPixels,
            .height = rectangle.height
        };
    }

    Rectangle cutTop(Rectangle &rectangle, float amountPixels) {
        amountPixels        = std::fminf(amountPixels, rectangle.height);
        const Rectangle out = {
            .x      = rectangle.x,
            .y      = rectangle.y,
            .width  = rectangle.width,
            .height = amountPixels
        };
        rectangle.y      += amountPixels;
        rectangle.height -= amountPixels;
        return out;
    }

    Rectangle cutBottom(Rectangle &rectangle, float amountPixels) {
        amountPixels     = std::fminf(amountPixels, rectangle.height);
        rectangle.height -= amountPixels;
        return {
            .x      = rectangle.x,
            .y      = rectangle.y,
            .width  = rectangle.width,
            .height = amountPixels
        };
    }
}

namespace RectangleCut {
    Rectangle cut(Rectangle &rectangle, const RectangleCutSide side, const float amountPixels) {
        switch (side) {
            case RectCut_Left:
                return cutLeft(rectangle, amountPixels);
            case RectCut_Right:
                return cutRight(rectangle, amountPixels);
            case RectCut_Top:
                return cutTop(rectangle, amountPixels);
            case RectCut_Bottom:
                return cutBottom(rectangle, amountPixels);
            default:
                return {.x = 0, .y = 0, .width = 0, .height = 0};
        }
    }

    bool button(Rectangle &            rectangle,
                const RectangleCutSide side,
                const std::string &    label,
                const int              fontSize) {
        if (side == RectCut_Top || side == RectCut_Bottom) {
            const int       textWidth        = MeasureText(label.c_str(), fontSize);
            const Rectangle textBoxRectangle = cut(rectangle, side, static_cast<float>(fontSize));
            DrawRectangleRec(textBoxRectangle, RED);
            DrawText(label.c_str(),
                     textBoxRectangle.x + (textBoxRectangle.width - textWidth) / 2,
                     textBoxRectangle.y,
                     fontSize,
                     BLUE);

            if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) &&
                CheckCollisionPointRec(GetMousePosition(), textBoxRectangle)) { return true; }
            return false;
        }

        const int       textWidth        = MeasureText(label.c_str(), fontSize);
        const Rectangle textBoxRectangle = cut(rectangle, side, static_cast<float>(textWidth));
        DrawRectangleRec(textBoxRectangle, RED);
        DrawText(label.c_str(),
                 textBoxRectangle.x,
                 textBoxRectangle.y + (textBoxRectangle.height - fontSize) / 2,
                 fontSize,
                 BLUE);

        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(),
                textBoxRectangle)) { return true; }
        return false;
    }

    void text(Rectangle &            rectangle,
              const RectangleCutSide side,
              const std::string &    text,
              const int              fontSize) {
        if (side == RectCut_Top || side == RectCut_Bottom) {
            const int       textWidth        = MeasureText(text.c_str(), fontSize);
            const Rectangle textBoxRectangle = cut(rectangle, side, static_cast<float>(fontSize));
            DrawRectangleRec(textBoxRectangle, RED);
            DrawText(text.c_str(),
                     textBoxRectangle.x + (textBoxRectangle.width - textWidth) / 2,
                     textBoxRectangle.y,
                     fontSize,
                     BLUE);
            return;
        }

        const int       textWidth        = MeasureText(text.c_str(), fontSize);
        const Rectangle textBoxRectangle = cut(rectangle, side, static_cast<float>(textWidth));
        DrawRectangleRec(textBoxRectangle, RED);
        DrawText(text.c_str(),
                 textBoxRectangle.x,
                 textBoxRectangle.y + (textBoxRectangle.height - fontSize) / 2,
                 fontSize,
                 BLUE);
    }
}
