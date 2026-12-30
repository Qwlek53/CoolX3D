#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include "Constants.h"
#include "Map.h"
#include "Player.h"
#include "Texture.h"
#include "GameMaps.h"
#include "Color.h"
#include "Entity.h"

namespace {
    std::uint32_t framebuffer[WIDTH * HEIGHT];
    float newX;
    float newY;
    float playerDir = 0.0f;
    float speed = 2.0f;
    sf::Vector2<float> dir = {0.0f, 0.0f};
    float fov = 1.04719755f;
    float bobTimer = 0.0f;
    float camZ = 0.0f;
    float zBuffer[WIDTH];
}

int main() {
    sf::RenderWindow window(sf::VideoMode({640, 480}), "CoolX3D");
    sf::Texture screen = sf::Texture({WIDTH, HEIGHT});
    screen.setSmooth(false);
    window.setFramerateLimit(60);

    sf::Sprite screenSprite(screen);
    screenSprite.setScale({RENDER_WIDTH / WIDTH, RENDER_HEIGHT / HEIGHT});

    Map gameMap;
    gameMap.loadMap(map);
    Player player(
        static_cast<float>(MAP_WIDTH / 2) * TILE_SIZE,
        static_cast<float>(MAP_HEIGHT / 2) * TILE_SIZE,
        0.0f, 100);
    Texture texture;
    Color cl;

    std::vector<Entity> entities;
    entities.push_back(Entity(player.getX() / TILE_SIZE + cosf(playerDir) * 2.0f, player.getY() / TILE_SIZE + sinf(playerDir) * 2.0f, 0));
    entities.push_back(Entity(3.5f, 4.5f, 1));

    sf::Image img;
    const char *wallTexturePath = COOLX3D_ASSET_DIR "/walls.png";
    if (!img.loadFromFile(wallTexturePath)) {
        std::cerr << "Failed to load " << wallTexturePath << '\n';
        return 1;
    }
    if (img.getSize().x < 3 * TEX_WIDTH || img.getSize().y < TEX_HEIGHT) {
        std::cerr << "Invalid dimensions for " << wallTexturePath << '\n';
        return 1;
    }
    const std::uint32_t *sheet = reinterpret_cast<const std::uint32_t *>(img.getPixelsPtr());
    std::uint32_t tile[5][256];
    int sheetWidth = img.getSize().x;
    sf::Image fimg;
    const char *floorTexturePath = COOLX3D_ASSET_DIR "/floors.png";
    if (!fimg.loadFromFile(floorTexturePath)) {
        std::cerr << "Failed to load " << floorTexturePath << '\n';
        return 1;
    }
    if (fimg.getSize().x < 3 * TEX_WIDTH || fimg.getSize().y < TEX_HEIGHT) {
        std::cerr << "Invalid dimensions for " << floorTexturePath << '\n';
        return 1;
    }
    const std::uint32_t *fsheet = reinterpret_cast<const std::uint32_t *>(fimg.getPixelsPtr());
    std::uint32_t ftile[3][256];
    int fsheetWidth = fimg.getSize().x;

    for (int i = 0; i < 5; i++) {
        texture.getTile(i, 0, sheet, sheetWidth, tile[i]);
    }
    for (int i = 0; i < 3; i++) {
        texture.getTile(i, 0, fsheet, fsheetWidth, ftile[i]);
    }

    sf::Image spriteImg;
    const char *wPickupPath = COOLX3D_ASSET_DIR "/weaponpickup.png";
    if (!spriteImg.loadFromFile(wPickupPath)) {
        std::cerr << "Failed to load " << wPickupPath << '\n';
        return 1;
    }
    if (spriteImg.getSize().x < 2 * TEX_WIDTH || spriteImg.getSize().y < TEX_HEIGHT) {
        std::cerr << "Invalid dimensions for " << wPickupPath << '\n';
        return 1;
    }
    const int spriteSheetWidth = static_cast<int>(spriteImg.getSize().x);
    const std::uint32_t *spriteSheet = reinterpret_cast<const std::uint32_t *>(spriteImg.getPixelsPtr());
    std::uint32_t stiles[2][TEX_WIDTH * TEX_HEIGHT];
    for (int i = 0; i < 2; i++) {
        texture.getTile(i, 0, spriteSheet, spriteSheetWidth, stiles[i]);
    }

    sf::SoundBuffer buffer;
    if (!buffer.loadFromFile("../assets/snd/break.wav")) {
        std::cerr << "Failed to load sound\n";
        return -1;
    }
    sf::Sound sound(buffer);

    while (window.isOpen()) {
        const float playerX = player.getX() / TILE_SIZE;
        const float playerY = player.getY() / TILE_SIZE;
        int col = static_cast<int>(playerX);
        int row = static_cast<int>(playerY);
        dir = {cosf(playerDir), sinf(playerDir)};

        while (const std::optional <sf::Event>& event = window.pollEvent())
            if (event->is<sf::Event::Closed>()) window.close();

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::W)) {
            newX += dir.x * speed;
            newY += dir.y * speed;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::S)) {
            newX -= dir.x * speed;
            newY -= dir.y * speed;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) {
            newX += dir.y * speed;
            newY -= dir.x * speed;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) {
            newX -= dir.y * speed;
            newY += dir.x * speed;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            playerDir -= 0.08;
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            playerDir += 0.08;
        }

        if (newX != 0.0f || newY != 0.0f) {
            bobTimer += 0.25;
            camZ = 0.5f + sinf(bobTimer) * 0.04f;
        } else {
            bobTimer = 0.0f;
            camZ = 0.5f;
        }

        float focLength = WIDTH / (2.0 * tanf(fov / 2.0f));
        const float rayStep = fov / WIDTH;
        const float rayStepCos = cosf(rayStep);
        const float rayStepSin = sinf(rayStep);
        const float rayStartAngle = playerDir - fov / 2.0f + rayStep / 2.0f;
        float rayDirX = cosf(rayStartAngle);
        float rayDirY = sinf(rayStartAngle);
        const float viewDirX = cosf(playerDir);
        const float viewDirY = sinf(playerDir);
        // DDA
        for (int x = 0; x < WIDTH; x++) {
            int side;
            int hit = 0;
            float dist = 0;

            float deltaDistX = (rayDirX == 0.0f) ? INFINITY : fabsf(1.0f / rayDirX);
            float deltaDistY = (rayDirY == 0.0f) ? INFINITY : fabsf(1.0f / rayDirY);

            float stepX = (rayDirX < 0.0f) ? -1 : 1;
            float stepY = (rayDirY < 0.0f) ? -1 : 1;

            float sideX = (rayDirX < 0.0f) ? (playerX - col) * deltaDistX
                        : (col + 1.0 - playerX) * deltaDistX;
            float sideY = (rayDirY < 0.0f) ? (playerY - row) * deltaDistY
                        : (row + 1.0 - playerY) * deltaDistY;

            int mapX = col;
            int mapY = row;

            while (!hit) {
                if (sideX < sideY) {
                    sideX += deltaDistX;
                    mapX += stepX;
                    side = 0;
                } else {
                    sideY += deltaDistY;
                    mapY += stepY;
                    side = 1;
                }
                if (gameMap.getMapVal(mapX, mapY) > 0) {
                    hit = 1;
                    dist = (side == 0) ? sideX - deltaDistX : sideY - deltaDistY;
                }
            }
            if (gameMap.getMapVal(mapX, mapY) == 4 || gameMap.getMapVal(mapX, mapY) == 5) {
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LControl)) {
                    gameMap.setTile(mapX, mapY, 0);
                    sound.setVolume(80.f);
                    sound.play();
                }
            }

            float fisheyeFix = rayDirX * viewDirX + rayDirY * viewDirY;
            float playerDist = dist * fisheyeFix;
            if (playerDist < 0.1f) playerDist = 0.1f;
            float wallHeight = focLength / playerDist;
            float wallTop = HEIGHT / 2.0f - wallHeight * (1.0 - camZ);
            float wallBottom = HEIGHT / 2.0f + wallHeight * camZ;
            float t = wallTop;
            float b = wallBottom;
            if (t < 0) t = 0;
            if (b < 0) b = 0;
            if (b > HEIGHT) b = HEIGHT;

            float wallX = (side == 0) ? (playerY + dist * rayDirY)
                        : (playerX + dist * rayDirX);
            float texStep = static_cast<float>(TEX_HEIGHT) / wallHeight;
            float texPos = (t - wallTop) * texStep;
            wallX -= floorf(wallX);

            int texX = static_cast<int>(wallX * TEX_WIDTH);
            int texNum = gameMap.getMapVal(mapX, mapY) - 1;

            float shade = 1.0f / (1.0f + dist * 0.3);
            zBuffer[x] = playerDist;

            for (int y = t; y < b; y++) {
                int texY = static_cast<int>(texPos) & (TEX_HEIGHT - 1);
                texPos += texStep;
                std::uint32_t color = tile[texNum][texY * TEX_WIDTH + texX];
                if (side)
                    color = cl.shadeColor(color, 0.7);
                color = cl.shadeColor(color, shade);
                framebuffer[y * WIDTH + x] = color;
            }

            for (int y = b; y < HEIGHT; y++) {
                float d = camZ * focLength / (y - HEIGHT / 2.0f);
                float floorX = playerX + d * rayDirX / fisheyeFix;
                float floorY = playerY + d * rayDirY / fisheyeFix;

                int tx = static_cast<int>(floorX * 16) & 15;
                int ty = static_cast<int>(floorY * 16) & 15;
                float fdist = d / fisheyeFix;
                float fshade = 1.0f / (1.0f + fdist * 0.3);
                std::uint32_t color = ftile[2][ty * 16 + tx];
                framebuffer[y * WIDTH + x] = cl.shadeColor(color, fshade);
            }

            for (int y = t; y >= 0; y--) {
                float d = (1.0f - camZ) * focLength / (HEIGHT / 2.0f - y);
                float floorX = playerX + d * rayDirX / fisheyeFix;
                float floorY = playerY + d * rayDirY / fisheyeFix;

                int tx = static_cast<int>(floorX * 16) & 15;
                int ty = static_cast<int>(floorY * 16) & 15;
                float fdist = d / fisheyeFix;
                float fshade = 1.0f / (1.0f + fdist * 0.3);
                std::uint32_t color = ftile[0][ty * 16 + tx];
                framebuffer[y * WIDTH + x] = cl.shadeColor(color, fshade);
            }

            const float nextRayDirX = rayDirX * rayStepCos - rayDirY * rayStepSin;
            rayDirY = rayDirX * rayStepSin + rayDirY * rayStepCos;
            rayDirX = nextRayDirX;
        }
        // DDA END

        const int nextCol = static_cast<int>((player.getX() + newX) / TILE_SIZE);
        const int nextRow = static_cast<int>((player.getY() + newY) / TILE_SIZE);

        if (gameMap.getMapVal(nextCol, nextRow) == 0) {
            player.setX(player.getX() + newX);
            player.setY(player.getY() + newY);
        }

        newX = 0.0f;
        newY = 0.0f;

        const float planeX = -sinf(playerDir) * tanf(fov / 2.0f);
        const float planeY = cosf(playerDir) * tanf(fov / 2.0f);
        Entity::renderSprites(entities, framebuffer, zBuffer, playerX, playerY, cosf(playerDir), sinf(playerDir), planeX, planeY, camZ, stiles);
        screen.update(reinterpret_cast<const uint8_t*>(framebuffer));
        window.clear(sf::Color::Black);
        window.draw(screenSprite);
        window.display();

        // RESET TOP ROW
        for (int x = 0; x < WIDTH; x++) {
            framebuffer[x] = 0xFF000000;
        }
    }
}