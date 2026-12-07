#include <stdio.h>
#include "Bullet.h"

void BulletPool_Init(BulletPool *pool)
{
    pool->nextIndex = 0;
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        pool->items[i].pos = (Vector2){ 0.0f, 0.0f };
        pool->items[i].speed = (Vector2){ 0.0f, 0.0f };
        pool->items[i].size = (Vector2){ 5.0f, 15.0f };
        pool->items[i].active = false;
    }
}

bool BulletPool_Spawn(BulletPool *pool, Vector2 pos, Vector2 speed, Vector2 size)
{
    for (int offset = 0; offset < MAX_BULLETS; offset++)
    {
        int idx = (pool->nextIndex + offset) % MAX_BULLETS;
        if (!pool->items[idx].active)
        {
            pool->items[idx].pos = pos;
            pool->items[idx].speed = speed;
            pool->items[idx].size = size;
            pool->items[idx].active = true;

            pool->nextIndex = (idx + 1) % MAX_BULLETS;
            return true;
        }
    }
    return false; // Pool esaurito
}

void BulletPool_Despawn(Bullet *bullet)
{
    if (bullet != NULL)
    {
        bullet->active = false;
    }
}

void BulletPool_Update(BulletPool *pool, int screenHeight)
{
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        Bullet *b = &pool->items[i];
        if (!b->active) continue;

        b->pos.x += b->speed.x;
        b->pos.y += b->speed.y;

        // Rilascia il proiettile nel pool se esce fuori schermo
        if (b->pos.y + b->size.y < 0.0f || b->pos.y > (float)screenHeight ||
            b->pos.x + b->size.x < 0.0f || b->pos.x > 2000.0f)
        {
            BulletPool_Despawn(b);
        }
    }
}

void BulletPool_Draw(const BulletPool *pool, SpriteId spriteId)
{
    for (int i = 0; i < MAX_BULLETS; i++)
    {
        const Bullet *b = &pool->items[i];
        if (b->active)
        {
            float scale = (spriteId == SPRITE_BULLET_ENEMY) ? 2.0f : 1.0f;
            Vector2 drawPos = {
                (float)(int)b->pos.x,
                (float)(int)b->pos.y
            };
            Atlas_Draw(spriteId, drawPos, scale, WHITE);
        }
    }
}