#ifndef COOLX3D_TEXTURE_H
#define COOLX3D_TEXTURE_H
#include <cstdint>

#include "Constants.h"


class Texture {
private:
    static constexpr int dimensionX = TEX_WIDTH;
    static constexpr int dimensionY = TEX_HEIGHT;
    static constexpr int dimensions = dimensionX * dimensionY;
    std::uint32_t tileBuf[dimensions] = {0};
public:
    void getTile(int indexX, int indexY, const std::uint32_t *sheet, int sheetWidth, std::uint32_t put[dimensions]);
};


#endif //COOLX3D_TEXTURE_H