#ifndef EXPLOSION_H
#define EXPLOSION_H

#include "raylib.h"
#include "SpriteAtlas.h"
#include <stdbool.h>

#define MAX_EXPLOSIONS 32

typedef struct Explosion
{
    Vector2 pos;
    float scale;
    SpriteAnim anim;
    bool active;
} Explosion;

typedef struct ExplosionPool
{
    Explosion items[MAX_EXPLOSIONS];
    int nextIndex;
} ExplosionPool;

void ExplosionPool_Init(ExplosionPool *pool);
void ExplosionPool_Spawn(ExplosionPool *pool, Vector2 centerPos, float scale, float frameDuration);
void ExplosionPool_Update(ExplosionPool *pool, float dt);
void ExplosionPool_Draw(const ExplosionPool *pool);

#endif //EXPLOSION_H