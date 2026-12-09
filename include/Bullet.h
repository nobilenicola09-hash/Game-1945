#ifndef BULLET_H
#define BULLET_H
#include "SpriteAtlas.h"

#include "raylib.h"
#include <stdbool.h>

#define MAX_BULLETS 64

typedef struct {
    Vector2 pos;
    Vector2 speed;
    Vector2 size;
    bool active;
} Bullet;

typedef struct {
    Bullet items[MAX_BULLETS];
    int nextIndex;
} BulletPool;

void BulletPool_Init(BulletPool *pool);
bool BulletPool_Spawn(BulletPool *pool, Vector2 pos, Vector2 speed, Vector2 size);
void BulletPool_Despawn(Bullet *bullet);
void BulletPool_Update(BulletPool *pool, int screenHeight);
void BulletPool_Draw(const BulletPool *pool, SpriteId spriteId);

#endif //BULLET_H
