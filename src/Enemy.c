#include "Enemy.h"
#include <stddef.h>
#include <math.h>

void EnemyPool_Init(EnemyPool *pool)
{
    pool->nextIndex = 0;
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        pool->items[i].sprite = SPRITE_ENEMY_DARK_GREEN;
        pool->items[i].pos = (Vector2){ 0.0f, 0.0f };
        pool->items[i].speed = (Vector2){ 0.0f, 0.0f };
        pool->items[i].size = (Vector2){ 40.0f, 30.0f };
        pool->items[i].Health = 0;
        pool->items[i].shootTimer = 0.0f;
        pool->items[i].shootInterval = 1.5f;
        pool->items[i].active = false;
        pool->items[i].isBoss = false;
    }
}

bool EnemyPool_Spawn(EnemyPool *pool, Vector2 pos, Vector2 speed, Vector2 size, int Health)
{
    // Evita di spawnare sopra o troppo vicino a un nemico già attivo
    const float spawnPadding = 6.0f;
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        const Enemy *other = &pool->items[i];
        if (!other->active) continue;

        bool overlapX = (pos.x < other->pos.x + other->size.x + spawnPadding) &&
                        (pos.x + size.x + spawnPadding > other->pos.x);
        bool overlapY = (pos.y < other->pos.y + other->size.y + spawnPadding) &&
                        (pos.y + size.y + spawnPadding > other->pos.y);

        if (overlapX && overlapY)
        {
            return false;
        }
    }

    for (int offset = 0; offset < MAX_ENEMIES; offset++)
    {
        int idx = (pool->nextIndex + offset) % MAX_ENEMIES;
        if (!pool->items[idx].active)
        {
            int randomSprite = GetRandomValue(0, 3);
            pool->items[idx].sprite = (SpriteId)(SPRITE_ENEMY_DARK_GREEN + randomSprite);
            pool->items[idx].pos = pos;
            pool->items[idx].speed = speed;
            pool->items[idx].size = size;
            pool->items[idx].Health = Health;
            pool->items[idx].shootTimer = 0.0f;
            pool->items[idx].shootInterval = GetRandomValue(8, 25) / 10.0f;
            pool->items[idx].active = true;
            pool->items[idx].isBoss = false;

            pool->nextIndex = (idx + 1) % MAX_ENEMIES;
            return true;
        }
    }
    return false;
}

bool EnemyPool_SpawnBoss(EnemyPool *pool, Vector2 pos, Vector2 speed, Vector2 size)
{
    for (int offset = 0; offset < MAX_ENEMIES; offset++)
    {
        int idx = (pool->nextIndex + offset) % MAX_ENEMIES;
        if (!pool->items[idx].active)
        {
            pool->items[idx].sprite = SPRITE_BOSS_SHIP;
            pool->items[idx].pos = pos;
            pool->items[idx].speed = speed;
            pool->items[idx].size = size;
            pool->items[idx].Health = 250;
            pool->items[idx].shootTimer = 0.30f;
            pool->items[idx].shootInterval = 0.40f;
            pool->items[idx].active = true;
            pool->items[idx].isBoss = true;

            pool->nextIndex = (idx + 1) % MAX_ENEMIES;
            return true;
        }
    }
    return false;
}

void EnemyPool_Despawn(Enemy *enemy)
{
    if (enemy != NULL)
    {
        enemy->active = false;
        enemy->isBoss = false;
    }
}

void EnemyPool_Update(EnemyPool *pool, BulletPool *enemyBullets, int screenWidth, int screenHeight)
{
    float dt = GetFrameTime();
    static float stepTimer = 0.0f;
    const float stepInterval = 0.65f;
    const float stepDown = 4.0f;

    stepTimer += dt;
    bool doStepDown = false;
    if (stepTimer >= stepInterval)
    {
        stepTimer = 0.0f;
        doStepDown = true;
    }

    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        Enemy *e = &pool->items[i];
        if (!e->active) continue;

        if (e->Health <= 0)
        {
            EnemyPool_Despawn(e);
            continue;
        }

        // Movimento orizzontale
        e->pos.x += e->speed.x;

        // Rimbalzo sui bordi laterali
        if (e->pos.x <= 0.0f)
        {
            e->pos.x = 0.0f;
            if (e->speed.x < 0.0f)
            {
                e->speed.x *= -1.0f;
                e->pos.y += stepDown;
            }
        }
        else if (e->pos.x + e->size.x >= (float)screenWidth)
        {
            e->pos.x = (float)screenWidth - e->size.x;
            if (e->speed.x > 0.0f)
            {
                e->speed.x *= -1.0f;
                e->pos.y += stepDown;
            }
        }

        // Discesa lenta a scatti stile Space Invaders
        if (doStepDown)
        {
            e->pos.y += stepDown;
        }

        // Se scende oltre il fondo dello schermo, despawna
        if (e->pos.y > (float)screenHeight)
        {
            EnemyPool_Despawn(e);
            continue;
        }
    }

    // Impedisce ai nemici attivi di sovrapporsi tra loro
    const float minGap = 2.0f;
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        Enemy *a = &pool->items[i];
        if (!a->active) continue;

        for (int j = i + 1; j < MAX_ENEMIES; j++)
        {
            Enemy *b = &pool->items[j];
            if (!b->active) continue;

            bool overlapX = (a->pos.x < b->pos.x + b->size.x + minGap) &&
                            (a->pos.x + a->size.x + minGap > b->pos.x);
            bool overlapY = (a->pos.y < b->pos.y + b->size.y + minGap) &&
                            (a->pos.y + a->size.y + minGap > b->pos.y);

            if (overlapX && overlapY)
            {
                float overlapWidth = fminf(a->pos.x + a->size.x + minGap, b->pos.x + b->size.x + minGap) -
                                     fmaxf(a->pos.x, b->pos.x);
                float overlapHeight = fminf(a->pos.y + a->size.y + minGap, b->pos.y + b->size.y + minGap) -
                                      fmaxf(a->pos.y, b->pos.y);

                if (overlapWidth < overlapHeight)
                {
                    float push = overlapWidth * 0.5f;
                    if (a->pos.x < b->pos.x)
                    {
                        a->pos.x -= push;
                        b->pos.x += push;
                        if (a->speed.x > 0.0f) a->speed.x *= -1.0f;
                        if (b->speed.x < 0.0f) b->speed.x *= -1.0f;
                    }
                    else
                    {
                        a->pos.x += push;
                        b->pos.x -= push;
                        if (a->speed.x < 0.0f) a->speed.x *= -1.0f;
                        if (b->speed.x > 0.0f) b->speed.x *= -1.0f;
                    }
                }
                else
                {
                    float push = overlapHeight * 0.5f;
                    if (a->pos.y < b->pos.y)
                    {
                        a->pos.y -= push;
                        b->pos.y += push;
                    }
                    else
                    {
                        a->pos.y += push;
                        b->pos.y -= push;
                    }
                }

                // Riallinea ai bordi laterali se la spinta ha portato uno dei due fuori
                if (a->pos.x < 0.0f) a->pos.x = 0.0f;
                if (a->pos.x + a->size.x > (float)screenWidth) a->pos.x = (float)screenWidth - a->size.x;
                if (b->pos.x < 0.0f) b->pos.x = 0.0f;
                if (b->pos.x + b->size.x > (float)screenWidth) b->pos.x = (float)screenWidth - b->size.x;
            }
        }
    }

    // Gestione sparo dopo aver risolto eventuali spostamenti
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        Enemy *e = &pool->items[i];
        if (!e->active) continue;

        if (e->pos.y >= 0.0f)
        {
            e->shootTimer += dt;
            if (e->shootTimer >= e->shootInterval)
            {
                e->shootTimer = 0.0f;

                if (enemyBullets != NULL)
                {
                    Vector2 bulletSize = { 16.0f, 16.0f };
                    Vector2 spawnPos = {
                        e->pos.x + (e->size.x * 0.5f) - (bulletSize.x * 0.5f),
                        e->pos.y + e->size.y
                    };

                    if (e->isBoss)
                    {
                        e->shootInterval = 0.40f;
                        BulletPool_Spawn(enemyBullets, spawnPos, (Vector2){  0.0f, 6.5f }, bulletSize);
                        BulletPool_Spawn(enemyBullets, spawnPos, (Vector2){ -2.5f, 6.0f }, bulletSize);
                        BulletPool_Spawn(enemyBullets, spawnPos, (Vector2){  2.5f, 6.0f }, bulletSize);
                    }
                    else
                    {
                        e->shootInterval = GetRandomValue(8, 25) / 10.0f;
                        BulletPool_Spawn(enemyBullets, spawnPos, (Vector2){ 0.0f, 6.0f }, bulletSize);
                    }
                }
            }
        }
    }
}

void EnemyPool_Draw(const EnemyPool *pool)
{
    const float enemyVisualScale = 1.3f;

    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        const Enemy *e = &pool->items[i];
        if (e->active)
        {
            Rectangle src = Atlas_GetRect(e->sprite);
            if (src.width > 0.0f && src.height > 0.0f)
            {
                float scaleX = e->size.x / src.width;
                float scaleY = e->size.y / src.height;
                float scale = ((scaleX < scaleY) ? scaleX : scaleY) * enemyVisualScale;

                Vector2 drawPos = {
                    (float)(int)e->pos.x,
                    (float)(int)e->pos.y
                };

                Atlas_Draw(e->sprite, drawPos, scale, WHITE);
            }
        }
    }
}