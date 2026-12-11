#include "story.h"
#include <algorithm>

float story::fadeIn(float seconds, float duration) {
    return std::clamp(seconds / duration, 0.0f, 1.0f);
}

float story::fadeOut(float seconds, float start, float duration) {
    return 1.0f - fadeIn(seconds - start, duration);
}