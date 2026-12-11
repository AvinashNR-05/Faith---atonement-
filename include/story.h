#pragma once

enum class Scene { Date, Crash, Titles, Menu, Gameplay };

namespace story {
    float fadeIn(float seconds, float duration);
    float fadeOut(float seconds, float start, float duration);
}