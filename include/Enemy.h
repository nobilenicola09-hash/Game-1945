#ifndef ENEMY_H
#define ENEMY_H

#include "raylib.h"
#include "SpriteAtlas.h"
#include "Bullet.h"
#include <stdbool.h>

#define MAX_ENEMIES 10

typedef struct Enemy
{
    SpriteId sprite;
    Vector2 pos;
    Vector2 speed;
    Vector2 size;
    int Health;
    float shootTimer;
    float shootInterval;
    bool active;
    bool isBoss;
} Enemy;

typedef struct EnemyPool
{
    Enemy items[MAX_ENEMIES];
    int nextIndex;
} EnemyPool;

void EnemyPool_Init(EnemyPool *pool);
bool EnemyPool_Spawn(EnemyPool *pool, Vector2 pos, Vector2 speed, Vector2 size, int Health);
bool EnemyPool_SpawnBoss(EnemyPool *pool, Vector2 pos, Vector2 speed, Vector2 size);
void EnemyPool_Despawn(Enemy *enemy);
void EnemyPool_Update(EnemyPool *pool, BulletPool *enemyBullets, int screenWidth, int screenHeight);
void EnemyPool_Draw(const EnemyPool *pool);

#endif // ENEMY_H