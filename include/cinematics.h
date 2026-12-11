#pragma once

#include "raylib.h"
#include <memory>

class Cinematic {
public:
    Cinematic();
    ~Cinematic();

    Cinematic(const Cinematic&) = delete;
    Cinematic& operator=(const Cinematic&) = delete;

    void start();
    void update();
    void draw(Rectangle destination) const;
    bool finished() const;
    float brightness() const;

private:
    struct Impl;
    std::unique_ptr<Impl> impl;
};