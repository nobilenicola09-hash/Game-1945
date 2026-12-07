#include "Explosion.h"

static const SpriteId kExplosionFrames[7] = {
    SPRITE_EXPLOSION_0,
    SPRITE_EXPLOSION_1,
    SPRITE_EXPLOSION_2,
    SPRITE_EXPLOSION_3,
    SPRITE_EXPLOSION_4,
    SPRITE_EXPLOSION_5,
    SPRITE_EXPLOSION_6
};

void ExplosionPool_Init(ExplosionPool *pool)
{
    if (!pool) return;
    pool->nextIndex = 0;
    for (int i = 0; i < MAX_EXPLOSIONS; i++)
    {
        pool->items[i].active = false;
        pool->items[i].pos = (Vector2){0.0f, 0.0f};
        pool->items[i].scale = 1.0f;
    }
}

void ExplosionPool_Spawn(ExplosionPool *pool, Vector2 centerPos, float scale, float frameDuration)
{
    if (!pool) return;

    for (int offset = 0; offset < MAX_EXPLOSIONS; offset++)
    {
        int idx = (pool->nextIndex + offset) % MAX_EXPLOSIONS;
        if (!pool->items[idx].active)
        {
            Rectangle src = Atlas_GetRect(SPRITE_EXPLOSION_0);
            float w = (src.width > 0.0f) ? src.width * scale : 0.0f;
            float h = (src.height > 0.0f) ? src.height * scale : 0.0f;

            pool->items[idx].pos = (Vector2){
                centerPos.x - (w * 0.5f),
                centerPos.y - (h * 0.5f)
            };
            pool->items[idx].scale = scale;
            pool->items[idx].anim = Atlas_AnimCreate(kExplosionFrames, 7, frameDuration, false);
            pool->items[idx].active = true;

            pool->nextIndex = (idx + 1) % MAX_EXPLOSIONS;
            return;
        }
    }
}

void ExplosionPool_Update(ExplosionPool *pool, float dt)
{
    if (!pool) return;
    for (int i = 0; i < MAX_EXPLOSIONS; i++)
    {
        Explosion *ex = &pool->items[i];
        if (!ex->active) continue;

        Atlas_AnimUpdate(&ex->anim, dt);
        if (ex->anim.finished)
        {
            ex->active = false;
        }
    }
}

void ExplosionPool_Draw(const ExplosionPool *pool)
{
    if (!pool) return;
    for (int i = 0; i < MAX_EXPLOSIONS; i++)
    {
        const Explosion *ex = &pool->items[i];
        if (ex->active)
        {
            Atlas_AnimDraw(&ex->anim, ex->pos, ex->scale, WHITE);
        }
    }
}