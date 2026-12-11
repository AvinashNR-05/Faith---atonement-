#pragma once

#include "raylib.h"

namespace collision {
    bool feetTouch(Vector2 feet, Rectangle area);
    Vector2 moveAroundSolid(Vector2 feet, Vector2 delta, Rectangle solid);
    Vector2 insideShed(Vector2 feet);
}