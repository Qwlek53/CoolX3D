#ifndef COOLX3D_COLOR_H
#define COOLX3D_COLOR_H
#include <cstdint>

class Color {
public:
    static std::uint32_t shadeColor(std::uint32_t color, float factor);
};


#endif //COOLX3D_COLOR_H