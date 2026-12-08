#include "CheckCollision.h"
#include <stddef.h>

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
    AudioManager *audio,
    ScoreUI *score)
{
    if (invulnTimer != NULL && *invulnTimer > 0.0f)
    {
        *invulnTimer -= GetFrameTime();
        if (*invulnTimer < 0.0f)
            *invulnTimer = 0.0f;
    }

    Rectangle playerRect = {playerPos.x, playerPos.y, playerSize.x, playerSize.y};

    // 1. Proiettili del player vs Nemici
    if (playerBullets != NULL && enemies != NULL)
    {
        for (int i = 0; i < MAX_BULLETS; i++)
        {
            if (!playerBullets->items[i].active)
                continue;

            Rectangle pBulletRect = {
                playerBullets->items[i].pos.x,
                playerBullets->items[i].pos.y,
                playerBullets->items[i].size.x,
                playerBullets->items[i].size.y};

            for (int j = 0; j < MAX_ENEMIES; j++)
            {
                if (!enemies->items[j].active)
                    continue;

                Rectangle enemyRect = {
                    enemies->items[j].pos.x,
                    enemies->items[j].pos.y,
                    enemies->items[j].size.x,
                    enemies->items[j].size.y};

                if (CheckCollisionRecs(pBulletRect, enemyRect))
                {
                    playerBullets->items[i].active = false;
                    enemies->items[j].Health -= 25;

                    if (enemies->items[j].Health <= 0)
                    {
                        Vector2 center = {
                            enemies->items[j].pos.x + enemies->items[j].size.x * 0.5f,
                            enemies->items[j].pos.y + enemies->items[j].size.y * 0.5f};
                        ExplosionPool_Spawn(explosions, center, 0.7f, 0.06f);
                        AudioManager_PlayEnemyExplosion(audio);
                        ScoreUI_Add(score, 10);
                        EnemyPool_Despawn(&enemies->items[j]);
                    }
                    break;
                }
            }
        }
    }

    // 2. Player vs PowerUp
    if (powerUps != NULL)
    {
        for (int i = 0; i < MAX_POWERUPS; i++)
        {
            PowerUp *p = &powerUps->items[i];
            if (!p->active)
                continue;

            Rectangle powerUpRect = {
                p->position.x - p->radius,
                p->position.y - p->radius,
                p->radius * 2.0f,
                p->radius * 2.0f};

            if (CheckCollisionRecs(playerRect, powerUpRect))
            {
                p->active = false;
                if (p->type == POWERUP_SHIELD && hasShield != NULL)
                {
                    *hasShield = true;
                }
                p->type = POWERUP_NONE;
            }
        }
    }

    // 3. Proiettili dei nemici vs Player (1 danno + 2s invulnerabilita', o assorbito da 1 hit di scudo)
    if (enemyBullets != NULL)
    {
        for (int i = 0; i < MAX_BULLETS; i++)
        {
            if (!enemyBullets->items[i].active)
                continue;

            Rectangle eBulletRect = {
                enemyBullets->items[i].pos.x,
                enemyBullets->items[i].pos.y,
                enemyBullets->items[i].size.x,
                enemyBullets->items[i].size.y};

            if (CheckCollisionRecs(eBulletRect, playerRect))
            {
                enemyBullets->items[i].active = false;

                bool isInvulnerable = (invulnTimer != NULL && *invulnTimer > 0.0f);
                if (!isInvulnerable)
                {
                    if (hasShield != NULL && *hasShield)
                    {
                        *hasShield = false;
                        if (invulnTimer != NULL)
                        {
                            *invulnTimer = 0.5f;
                        }
                    }
                    else
                    {
                        if (playerHealth != NULL)
                        {
                            *playerHealth -= 1;
                        }
                        if (invulnTimer != NULL)
                        {
                            *invulnTimer = 2.0f;
                        }
                    }
                }
            }
        }
    }

    // 4. Nemici vs Player (impatto diretto)
    if (enemies != NULL)
    {
        for (int j = 0; j < MAX_ENEMIES; j++)
        {
            if (!enemies->items[j].active)
                continue;

            Rectangle enemyRect = {
                enemies->items[j].pos.x,
                enemies->items[j].pos.y,
                enemies->items[j].size.x,
                enemies->items[j].size.y};

            if (CheckCollisionRecs(enemyRect, playerRect))
            {
                bool isInvulnerable = (invulnTimer != NULL && *invulnTimer > 0.0f);
                if (!isInvulnerable)
                {
                    if (hasShield != NULL && *hasShield)
                    {
                        *hasShield = false;
                        if (invulnTimer != NULL)
                        {
                            *invulnTimer = 0.5f;
                        }
                    }
                    else
                    {
                        if (playerHealth != NULL)
                        {
                            *playerHealth -= 1;
                        }
                        if (invulnTimer != NULL)
                        {
                            *invulnTimer = 2.0f;
                        }
                    }
                }
            }
        }
    }
}