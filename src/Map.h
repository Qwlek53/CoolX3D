#ifndef COOLX3D_MAP_H
#define COOLX3D_MAP_H

#include "Constants.h"

class Map {
private:
    int map[MAP_DIMENSIONS];
public:
    int getMapVal(int indexX, int indexY) const;
    void loadMap(int map[MAP_DIMENSIONS]);
};


#endif //COOLX3D_MAP_H