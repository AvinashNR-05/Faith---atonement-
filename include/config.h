#pragma once

#include "raylib.h"
#include <filesystem>
#include <stdexcept>
#include <string>

namespace config {
    namespace fs = std::filesystem;

    inline constexpr int chunkWidth = 800;
    inline constexpr int chunkHeight = 600;

    // Landscape viewport in artwork pixels. The camera follows John's feet.
    inline constexpr int viewWidth = 640;
    inline constexpr int viewHeight = 360;
    inline constexpr float walkSpeed = 175.0f;
    inline constexpr float johnHeight = 54.0f;

    inline fs::path findAssets() {
        for (auto start : {fs::current_path(), fs::path(GetApplicationDirectory())}) {
            for (auto dir = start; !dir.empty(); dir = dir.parent_path()) {
                if (fs::is_directory(dir / "assets" / "graphics_environment"))
                    return dir / "assets";
                if (dir == dir.root_path()) break;
            }
        }
        throw std::runtime_error("Cannot find assets/graphics_environment.");
    }

    inline fs::path asset(const char* folder, const std::string& filename) {
        static const fs::path root = findAssets();
        return root / folder / filename;
    }

    inline Texture2D png(const char* folder, const std::string& filename) {
        const auto path = asset(folder, filename).string();
        Texture2D image = LoadTexture(path.c_str());
        if (!image.id) throw std::runtime_error("Cannot load " + path);
        SetTextureFilter(image, TEXTURE_FILTER_POINT);
        return image;
    }
}