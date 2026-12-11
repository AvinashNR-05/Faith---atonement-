#include "ui.h"
#include "config.h"
#include <algorithm>

namespace {
    constexpr Rectangle playBox{255, 183, 130, 31};

    void centered(Texture2D t, float centerY, float maxW, float maxH, float alpha) {
        const float scale = std::min(maxW / t.width, maxH / t.height);
        const float w = t.width * scale, h = t.height * scale;
        DrawTexturePro(t, {0, 0, float(t.width), float(t.height)},
                       {(config::viewWidth - w) / 2, centerY - h / 2, w, h},
                       {}, 0, Fade(WHITE, alpha));
    }

    void button(Rectangle box, const char* label, Color color) {
        DrawRectangleLinesEx(box, 1, color);
        constexpr int size = 16;
        const int x = int(box.x + (box.width - MeasureText(label, size)) / 2);
        DrawText(label, x, int(box.y + (box.height - size) / 2), size, color);
    }
}

UI::UI() {
    date = config::png("graphics_ui", "date_place.png");
    faith = config::png("graphics_ui", "faith_txt.png");
    atonement = config::png("graphics_ui", "atonement.png");
}

UI::~UI() {
    UnloadTexture(date);
    UnloadTexture(faith);
    UnloadTexture(atonement);
}

void UI::drawDate(float alpha) const {
    centered(date, 180, 600, 320, alpha);
}

void UI::drawTitles(float faithAlpha, float atonementAlpha) const {
    centered(faith, 135, 310, 95, faithAlpha);
    centered(atonement, 210, 195, 45, atonementAlpha);
}

void UI::drawMenu() const {
    centered(faith, 75, 290, 86, 1);
    centered(atonement, 140, 180, 40, 1);

    button(playBox, "PLAY", WHITE);
    button({playBox.x, 225, playBox.width, playBox.height}, "SAVES", GRAY);
    button({playBox.x, 267, playBox.width, playBox.height}, "SETTINGS", GRAY);
}

bool UI::playPressed(Vector2 mouse) const {
    return IsKeyPressed(KEY_ENTER) ||
           (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(mouse, playBox));
}