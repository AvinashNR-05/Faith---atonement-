#pragma once

#include "raylib.h"
#include <array>

enum class Facing { Front, Back, Left, Right };

class Player {
public:
    Player();
    ~Player();

    Player(const Player&) = delete;
    Player& operator=(const Player&) = delete;

    Vector2 feet{501, 350};
    Vector2 readMovement(float dt);
    void draw() const;

private:
    enum Pose {
        FrontLeft, FrontRight, BackLeft, BackRight,
        FrontStepL, FrontStepR, BackStepL, BackStepR,
        SideLeft, SideRight, Cross, Count
    };

    std::array<Texture2D, Count> sprites{};
    Pose pose = FrontRight;
    Facing facing = Facing::Front;
    bool looksLeft = false;
    float walkTime = 0;
};