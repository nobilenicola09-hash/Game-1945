#include "PlayerMovment.h"

void UpdatePlayerMovement(
    Vector2 *PlayerPosition,
    Vector2 PlayerSize,
    Vector2 playerDrawSize,
    float speed,
    BulletPool *pool,
    int health,
    int screenHeight,
    int screenWidth
)
{
    (void)PlayerSize;
    (void)health;

    //-- FOR PLAYER ARROW MOVMENT--//
    if (IsKeyDown(KEY_RIGHT)) PlayerPosition->x += speed;
    if (IsKeyDown(KEY_LEFT))  PlayerPosition->x -= speed;
    if (IsKeyDown(KEY_UP))    PlayerPosition->y -= speed;
    if (IsKeyDown(KEY_DOWN))  PlayerPosition->y += speed;

    //-FOR SCREEN LIMIT (basato sulla dimensione reale disegnata)--//
    float hudHeight = 85.0f;
    float maxX = (float)screenWidth - playerDrawSize.x;
    float maxY = (float)screenHeight - hudHeight - playerDrawSize.y;

    if (maxX < 0.0f) maxX = 0.0f;
    if (maxY < 0.0f) maxY = 0.0f;

    if (PlayerPosition->x < 0.0f) PlayerPosition->x = 0.0f;
    if (PlayerPosition->x > maxX) PlayerPosition->x = maxX;

    if (PlayerPosition->y < 0.0f) PlayerPosition->y = 0.0f;
    if (PlayerPosition->y > maxY) PlayerPosition->y = maxY;

    //--FOR SHOOT BULLET --//
    if (IsKeyPressed(KEY_SPACE))
    {
        Vector2 spawnPos = {
            PlayerPosition->x + (playerDrawSize.x / 2.0f) - 2.5f,
            PlayerPosition->y - 15.0f
        };
        Vector2 bulletSpeed = { 0.0f, -8.0f };
        Vector2 bulletSize = { 5.0f, 15.0f };
        BulletPool_Spawn(pool, spawnPos, bulletSpeed, bulletSize);
    }

    BulletPool_Update(pool, screenHeight);
}