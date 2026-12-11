#include "world.h"
#include "collision.h"
#include "config.h"
#include <webp/decode.h>
#include <algorithm>
#include <fstream>
#include <iterator>
#include <vector>

namespace {
    enum class Edge { North, East, South, West };

    struct Link {
        Room from;
        Edge edge;
        Room to;
    };

    constexpr Link links[] = {
        {Room::A, Edge::North, Room::B},
        {Room::B, Edge::South, Room::A},
        {Room::B, Edge::North, Room::C},
        {Room::C, Edge::South, Room::B},
        {Room::B, Edge::East,  Room::D},
        {Room::D, Edge::West,  Room::B},
        {Room::B, Edge::West,  Room::E},
        {Room::E, Edge::East,  Room::B},
        {Room::C, Edge::East,  Room::ShedOutside},
        {Room::ShedOutside, Edge::West, Room::C}
    };

    // Explicit decoding also works with raylib builds lacking WebP support.
    Texture2D loadBackground(const char* stem) {
        const auto path = config::asset("graphics_environment",
                                        std::string(stem) + ".webp");
        if (!std::filesystem::exists(path))
            return config::png("graphics_environment", std::string(stem) + ".png");

        std::ifstream file(path, std::ios::binary);
        std::vector<unsigned char> bytes{
            std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>()};

        int width = 0, height = 0;
        auto* pixels = WebPDecodeRGBA(bytes.data(), bytes.size(), &width, &height);
        if (!pixels) throw std::runtime_error("Cannot decode " + path.string());

        Image image{pixels, width, height, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
        Texture2D texture = LoadTextureFromImage(image);
        WebPFree(pixels);
        if (!texture.id) throw std::runtime_error("Cannot upload " + path.string());

        SetTextureFilter(texture, TEXTURE_FILTER_POINT);
        return texture;
    }
}

World::World() {
    const char* stems[] = {
        "A_chunk", "B_chunk", "C_chunk", "D_chunk", "E_chunk",
        "shed_chunk", "shed_inside"
    };
    for (std::size_t i = 0; i < backgrounds.size(); ++i)
        backgrounds[i] = loadBackground(stems[i]);
}

World::~World() {
    for (auto background : backgrounds) UnloadTexture(background);
}

bool World::move(Vector2& feet, Vector2 delta) {
    Vector2 next{feet.x + delta.x, feet.y + delta.y};

    if (current == Room::ShedInside) {
        feet = collision::insideShed(next);
        return delta.y > 0 && feet.y >= 480;
    }

    if (current == Room::ShedOutside) {
        // Enter from the path below the door. The rest of the facade is solid.
        constexpr Rectangle threshold{451, 259, 28, 9};
        if (delta.y < 0 && feet.y >= 265 && collision::feetTouch(next, threshold))
            return true;
        next = collision::moveAroundSolid(feet, delta, {420, 164, 115, 100});
    }

    constexpr float w = config::chunkWidth;
    constexpr float h = config::chunkHeight;

    for (const auto& link : links) {
        if (link.from != current) continue;
        bool crossed = false;
        switch (link.edge) {
            case Edge::North:
                if (next.y <= 0) { next.y = h - 8; crossed = true; }
                break;
            case Edge::South:
                if (next.y >= h) { next.y = 8; crossed = true; }
                break;
            case Edge::West:
                if (next.x <= 0) { next.x = w - 8; crossed = true; }
                break;
            case Edge::East:
                if (next.x >= w) { next.x = 8; crossed = true; }
                break;
        }
        if (crossed) {
            current = link.to;
            break;
        }
    }

    feet = {std::clamp(next.x, 0.0f, w), std::clamp(next.y, 0.0f, h)};
    return false;
}

void World::finishDoorway(Vector2& feet) {
    if (current == Room::ShedOutside) {
        current = Room::ShedInside;
        feet = {326, 456};
    } else if (current == Room::ShedInside) {
        current = Room::ShedOutside;
        feet = {465, 287};
    }
}

Camera2D World::camera(Vector2 feet) const {
    const float halfW = config::viewWidth / 2.0f;
    const float halfH = config::viewHeight / 2.0f;
    Vector2 target{
        std::clamp(feet.x, halfW, config::chunkWidth - halfW),
        std::clamp(feet.y - config::johnHeight / 2, halfH,
                   config::chunkHeight - halfH)
    };
    return {{halfW, halfH}, target, 0, 1};
}

void World::draw() const {
    const auto t = backgrounds[static_cast<std::size_t>(current)];
    DrawTexturePro(t, {0, 0, float(t.width), float(t.height)},
                   {0, 0, config::chunkWidth, config::chunkHeight},
                   {}, 0, WHITE);
}