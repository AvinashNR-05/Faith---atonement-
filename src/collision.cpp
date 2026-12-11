#include "collision.h"
#include <algorithm>

namespace collision {
    bool feetTouch(Vector2 feet, Rectangle area) {
        return CheckCollisionRecs({feet.x - 3, feet.y - 3, 6, 4}, area);
    }

    Vector2 moveAroundSolid(Vector2 feet, Vector2 delta, Rectangle solid) {
        Vector2 next = feet;
        if (!feetTouch({feet.x + delta.x, feet.y}, solid))
            next.x += delta.x;
        if (!feetTouch({next.x, feet.y + delta.y}, solid))
            next.y += delta.y;
        return next;
    }

    Vector2 insideShed(Vector2 feet) {
        // Artwork coordinates. The bottom opening spans roughly x=300..353.
        feet.x = std::clamp(feet.x, 289.0f, 512.0f);
        const bool inDoorway = feet.x >= 304 && feet.x <= 350;
        feet.y = std::clamp(feet.y, 228.0f, inDoorway ? 486.0f : 471.0f);
        return feet;
    }
}