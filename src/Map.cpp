#include "Map.h"

int Map::getMapVal(int indexX, int indexY) const {
    return map[indexY * MAP_WIDTH + indexX];
}

void Map::loadMap(int source[MAP_DIMENSIONS]) {
    for (int i = 0; i < MAP_DIMENSIONS; i++) {
        this->map[i] = source[i];
    }
}

void Map::setTile(int indexX, int indexY, int tile) {
    this->map[indexY * MAP_WIDTH + indexX] = tile;
}
