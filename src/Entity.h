#ifndef COOLX3D_ENTITY_H
#define COOLX3D_ENTITY_H
#include <cstdint>
#include <vector>
#include <algorithm>

#include "Constants.h"


class Entity {
public:

    float x, y;
    int texID;

    Entity(float startX, float startY, int texID)
    : x(startX), y(startY), texID(texID) {}
    static void renderSprites(
        std::vector<Entity>& entities,
        std::uint32_t framebuffer[WIDTH * HEIGHT],
        const float zBuffer[WIDTH],
        float playerX,
        float playerY,
        float dirX,
        float dirY,
        float planeX,
        float planeY,
        float camZ,
        const std::uint32_t stiles[2][TEX_WIDTH * TEX_HEIGHT]
        );
};


#endif //COOLX3D_ENTITY_H