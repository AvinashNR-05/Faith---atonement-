#pragma once

#include "raylib.h"
#include <array>
#include <cstddef>

enum class Room { A, B, C, D, E, ShedOutside, ShedInside, Count };

class World {
public:
    World();
    ~World();

    World(const World&) = delete;
    World& operator=(const World&) = delete;

    // True when a doorway calls for a fade. Outdoor edges switch immediately.
    bool move(Vector2& feet, Vector2 delta);
    void finishDoorway(Vector2& feet);
    Camera2D camera(Vector2 feet) const;
    void draw() const;

private:
    Room current = Room::A;
    std::array<Texture2D, static_cast<std::size_t>(Room::Count)> backgrounds{};
};