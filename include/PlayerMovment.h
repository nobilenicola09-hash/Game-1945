#ifndef PLAYER_MOVEMENT_H
#define PLAYER_MOVEMENT_H

#include "raylib.h"
#include "Bullet.h"

void UpdatePlayerMovement(
    Vector2 *PlayerPosition,
    Vector2 PlayerSize,
    Vector2 playerDrawSize,
    float speed,
    BulletPool *pool,
    int health,
    int screenHeight,
    int screenWidth
);

#endif //PLAYER_MOVMENT_H