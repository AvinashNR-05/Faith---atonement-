#pragma once

#include "raylib.h"

class UI {
public:
    UI();
    ~UI();

    UI(const UI&) = delete;
    UI& operator=(const UI&) = delete;

    void drawDate(float alpha) const;
    void drawTitles(float faithAlpha, float atonementAlpha) const;
    void drawMenu() const;
    bool playPressed(Vector2 mouse) const;

private:
    Texture2D date{}, faith{}, atonement{};
};