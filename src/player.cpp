#include "player.h"
#include "config.h"
#include <cmath>

Player::Player() {
    const char* names[Count] = {
        "idle_left.png", "idle_right.png",
        "idle_back_left.png", "idle_back_right.png",
        "walk_front_LFF.png", "walk_front_RFF.png",
        "walk_LFF.png", "walk_RFF.png",
        "walk_side_LFF.png", "walk_side_RFF.png", "crucifix.png"
    };

    for (int i = 0; i < Count; ++i)
        sprites[i] = config::png("graphics_entities", names[i]);
}

Player::~Player() {
    for (auto sprite : sprites) UnloadTexture(sprite);
}

Vector2 Player::readMovement(float dt) {
    if (IsKeyDown(KEY_C)) {
        pose = Cross;
        walkTime = 0;
        return {};
    }

    const int x = int(IsKeyDown(KEY_D)) - int(IsKeyDown(KEY_A));
    const int y = int(IsKeyDown(KEY_S)) - int(IsKeyDown(KEY_W));

    if (x == 0 && y == 0) {
        walkTime = 0;
        if (facing == Facing::Back)
            pose = looksLeft ? BackLeft : BackRight;
        else
            pose = looksLeft ? FrontLeft : FrontRight;
        return {};
    }

    if (x != 0) looksLeft = x < 0;
    if (y < 0) facing = Facing::Back;
    else if (y > 0) facing = Facing::Front;
    else facing = looksLeft ? Facing::Left : Facing::Right;

    walkTime = std::fmod(walkTime + dt, 0.32f);
    const bool secondStep = walkTime >= 0.16f;

    switch (facing) {
        case Facing::Back:  pose = secondStep ? BackStepR : BackStepL; break;
        case Facing::Front: pose = secondStep ? FrontStepR : FrontStepL; break;
        case Facing::Left:  pose = SideLeft; break;
        case Facing::Right: pose = SideRight; break;
    }

    const float step = config::walkSpeed * dt / std::hypot(float(x), float(y));
    return {x * step, y * step};
}

void Player::draw() const {
    const auto sprite = sprites[pose];
    const float h = config::johnHeight;
    const float w = h * sprite.width / sprite.height;
    DrawTexturePro(sprite, {0, 0, float(sprite.width), float(sprite.height)},
                   {std::round(feet.x), std::round(feet.y), w, h},
                   {w / 2, h}, 0, WHITE);
}