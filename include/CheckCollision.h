#ifndef COLLISION_H
#define COLLISION_H

#include "raylib.h"
#include "Bullet.h"
#include "Enemy.h"
#include "Explosion.h"
#include "AudioManager.h"
#include "Score.h"
#include "PowerUp.h"

void CheckCollisions(
    BulletPool *playerBullets,
    BulletPool *enemyBullets,
    EnemyPool *enemies,
    PowerUpManager *powerUps,
    Vector2 playerPos,
    Vector2 playerSize,
    int *playerHealth,
    bool *hasShield,
    float *invulnTimer,
    ExplosionPool *explosions,
    AudioManager *audiomanager,
    ScoreUI *score
);

#endif// COLLISION_H