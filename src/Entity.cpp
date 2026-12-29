#include "Entity.h"

void Entity::renderSprites(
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
) {
    // SORT THINGYS
    std::sort(entities.begin(), entities.end(), [&](const Entity& a, const Entity& b) {
        float distA = (playerX - a.x) * (playerX - a.x) + (playerY - a.y) * (playerY - a.y);
        float distB = (playerX - b.x) * (playerX - b.x) + (playerY - b.y) * (playerY - b.y);
        return distA > distB;
    });
    float invDet = 1.0f / (planeX * dirY - dirX * planeY);

    for (const auto &entity : entities) {
        if (entity.texID < 0 || entity.texID >= 2) continue;

        float dx = entity.x - playerX;
        float dy = entity.y - playerY;
        float camX = invDet * (dirY * dx - dirX * dy);
        float depth = invDet * (-planeY * dx + planeX * dy);

        if (depth <= 0.0f) continue;

        int centreX = (int)(WIDTH / 2.0) * (1.0f + camX / depth);
        int size = std::abs((int)(HEIGHT / depth));
        if (size <= 0) continue;

        const int spriteLeft = centreX - size / 2;
        int centreY = static_cast<int>(HEIGHT / 2.0f + size * (camZ - 0.5f));
        const int spriteTop = centreY - size / 2;
        const int startX = std::max(0, spriteLeft);
        const int endX = std::min(WIDTH, spriteLeft + size);
        const int startY = std::max(0, spriteTop);
        const int endY = std::min(HEIGHT, spriteTop + size);
        for (int x = startX; x < endX; x++) {
            if (depth < zBuffer[x]) {
                for (int y = startY; y < endY; y++) {
                    const int textureX = (x - spriteLeft) * TEX_WIDTH / size;
                    const int textureY = (y - spriteTop) * TEX_HEIGHT / size;
                    const std::uint32_t color = stiles[entity.texID][textureY * TEX_WIDTH + textureX];
                    const std::uint32_t alpha = color >> 24;
                    if (alpha == 0) continue;

                    const int framebufferIndex = y * WIDTH + x;
                    if (alpha == 255) {
                        framebuffer[framebufferIndex] = color;
                        continue;
                    }

                    const std::uint32_t background = framebuffer[framebufferIndex];
                    const std::uint32_t inverseAlpha = 255 - alpha;
                    const auto blendChannel = [&](int shift) {
                        const std::uint32_t foregroundChannel = (color >> shift) & 0xFFu;
                        const std::uint32_t backgroundChannel = (background >> shift) & 0xFFu;
                        return (foregroundChannel * alpha + backgroundChannel * inverseAlpha + 127) / 255;
                    };
                    framebuffer[framebufferIndex] = 0xFF000000u
                        | (blendChannel(16) << 16)
                        | (blendChannel(8) << 8)
                        | blendChannel(0);
                }
            }
        }
    }
}