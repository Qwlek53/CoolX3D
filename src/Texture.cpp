#include "Texture.h"
#include "Constants.h"

void Texture::getTile(int indexX, int indexY, const std::uint32_t *sheet, int sheetWidth, std::uint32_t put[256]) {
    int startx = indexX * TEX_WIDTH;
    int starty = indexY * TEX_HEIGHT;
    for (int i = 0; i < TEX_WIDTH; i++) {
        for (int j = 0; j < TEX_HEIGHT; j++) {
            const std::uint32_t pixel = sheet[(starty + j) * sheetWidth + (startx + i)];
            put[j * TEX_WIDTH + i] = pixel;
        }
    }
}
