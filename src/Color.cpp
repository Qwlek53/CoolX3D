#include "Color.h"

std::uint32_t Color::shadeColor(std::uint32_t color, float factor) {
    if (!(factor > 0.0f)) factor = 0.0f;
    if (factor > 1.0f) factor = 1.0f;

    const std::uint32_t alpha = color & 0xFF000000u;
    const std::uint32_t red = static_cast<std::uint32_t>(((color >> 16) & 0xFFu) * factor);
    const std::uint32_t green = static_cast<std::uint32_t>(((color >> 8) & 0xFFu) * factor);
    const std::uint32_t blue = static_cast<std::uint32_t>((color & 0xFFu) * factor);
    return alpha | (red << 16) | (green << 8) | blue;
}
