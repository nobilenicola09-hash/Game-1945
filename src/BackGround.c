#include "BackGround.h"

static SpriteId PickRandomPropSprite(void)
{
    int r = GetRandomValue(0, 2);
    if (r == 0) return SPRITE_BG_ISLAND_1;
    if (r == 1) return SPRITE_BG_ISLAND_2;
    return SPRITE_BG_ROCK;
}

static bool OverlapsAnyProp(const Background *bg, Vector2 pos, Vector2 size, int ignoreIndex)
{
    const float pad = 24.0f;
    for (int i = 0; i < MAX_BG_PROPS; i++)
    {
        if (i == ignoreIndex || !bg->props[i].active) continue;

        Rectangle rect = Atlas_GetRect(bg->props[i].sprite);
        float w = rect.width * bg->props[i].scale;
        float h = rect.height * bg->props[i].scale;

        bool ox = (pos.x < bg->props[i].pos.x + w + pad) &&
                  (pos.x + size.x + pad > bg->props[i].pos.x);
        bool oy = (pos.y < bg->props[i].pos.y + h + pad) &&
                  (pos.y + size.y + pad > bg->props[i].pos.y);

        if (ox && oy) return true;
    }
    return false;
}

static void TrySpawnProp(Background *bg, int screenWidth)
{
    for (int i = 0; i < MAX_BG_PROPS; i++)
    {
        if (!bg->props[i].active)
        {
            SpriteId sp = PickRandomPropSprite();
            Rectangle rect = Atlas_GetRect(sp);
            float scale = GetRandomValue(8, 13) / 10.0f; // variazione leggera tra 0.8x e 1.3x
            float w = rect.width * scale;
            float h = rect.height * scale;

            int maxX = (screenWidth > (int)w) ? (screenWidth - (int)w) : 0;
            Vector2 pos = {
                (float)GetRandomValue(0, maxX),
                -h - (float)GetRandomValue(10, 60)
            };

            if (OverlapsAnyProp(bg, pos, (Vector2){ w, h }, i))
            {
                return;
            }

            bg->props[i].sprite = sp;
            bg->props[i].scale = scale;
            bg->props[i].pos = pos;
            bg->props[i].active = true;
            return;
        }
    }
}

void Background_Init(Background *bg, SpriteId waterSprite, float tileScale, float scrollSpeed)
{
    bg->waterSprite = waterSprite;
    bg->tileScale = (tileScale > 0.0f) ? tileScale : 1.0f;
    bg->scrollSpeed = scrollSpeed;
    bg->scrollOffsetY = 0.0f;
    bg->spawnTimer = 0.0f;
    bg->spawnInterval = 2.2f;

    for (int i = 0; i < MAX_BG_PROPS; i++)
    {
        bg->props[i].active = false;
        bg->props[i].scale = 1.0f;
        bg->props[i].pos = (Vector2){ 0.0f, 0.0f };
        bg->props[i].sprite = SPRITE_BG_ISLAND_1;
    }
}

void Background_Update(Background *bg, float dt, int screenWidth, int screenHeight)
{
    Rectangle src = Atlas_GetRect(bg->waterSprite);
    float tileH = src.height * bg->tileScale;
    if (tileH > 0.0f)
    {
        bg->scrollOffsetY += bg->scrollSpeed * dt;
        while (bg->scrollOffsetY >= tileH) bg->scrollOffsetY -= tileH;
        while (bg->scrollOffsetY < 0.0f) bg->scrollOffsetY += tileH;
    }

    bg->spawnTimer += dt;
    if (bg->spawnTimer >= bg->spawnInterval)
    {
        bg->spawnTimer = 0.0f;
        bg->spawnInterval = GetRandomValue(15, 35) / 10.0f;
        TrySpawnProp(bg, screenWidth);
    }

    for (int i = 0; i < MAX_BG_PROPS; i++)
    {
        if (!bg->props[i].active) continue;

        bg->props[i].pos.y += bg->scrollSpeed * dt;

        Rectangle pRect = Atlas_GetRect(bg->props[i].sprite);
        float pH = pRect.height * bg->props[i].scale;
        if (bg->props[i].pos.y > (float)screenHeight + pH)
        {
            bg->props[i].active = false;
        }
    }
}

void Background_Draw(const Background *bg, int screenWidth, int screenHeight)
{
    Rectangle src = Atlas_GetRect(bg->waterSprite);
    float tileW = src.width * bg->tileScale;
    float tileH = src.height * bg->tileScale;

    if (tileW > 0.0f && tileH > 0.0f)
    {
        float startY = bg->scrollOffsetY - tileH;
        for (float y = startY; y < (float)screenHeight + tileH; y += tileH)
        {
            for (float x = 0.0f; x < (float)screenWidth + tileW; x += tileW)
            {
                Atlas_Draw(bg->waterSprite, (Vector2){ x, y }, bg->tileScale, WHITE);
            }
        }
    }

    for (int i = 0; i < MAX_BG_PROPS; i++)
    {
        if (!bg->props[i].active) continue;
        Atlas_Draw(bg->props[i].sprite, bg->props[i].pos, bg->props[i].scale, WHITE);
    }
}