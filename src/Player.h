#ifndef COOLX3D_PLAYER_H
#define COOLX3D_PLAYER_H

class Player {
private:
    float px{};
    float py{};
    float pdir{};
    int health{};
public:
    Player(float x, float y, float dir, int health);

    float getX() const;
    float getY() const;
    float getDir() const;
    void setX(float x);
    void setY(float y);
    void setDir(float dir);
};


#endif //COOLX3D_PLAYER_H