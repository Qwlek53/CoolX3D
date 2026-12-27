#include "Player.h"

Player::Player(float x, float y, float dir, int shealth) {
    setX(x);
    setY(y);
    setDir(dir);
    health = shealth;
}

float Player::getX() const {
    return px;
}
float Player::getY() const {
    return py;
}
float Player::getDir() const {
    return pdir;
}

void Player::setX(float x) {
    px = x;
}
void Player::setY(float y) {
    py = y;
}
void Player::setDir(float dir) {
    pdir = dir;
}