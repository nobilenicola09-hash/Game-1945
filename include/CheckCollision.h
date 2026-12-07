#ifndef COLLISION_H
#define COLLISION_H

#include "raylib.h"
#include "Bullet.h"
#include "Enemy.h"
#include "Explosion.h"
#include "AudioManager.h"
#include "Score.h"

void CheckCollisions(
    BulletPool *playerBullets,
    BulletPool *enemyBullets,
    EnemyPool *enemies,
    Vector2 playerPos,
    Vector2 playerSize,
    int *playerHealth,
    float *invulnTimer,
    ExplosionPool *explosions,
    AudioManager *audiomanager,
    ScoreUI *score
);

#endif