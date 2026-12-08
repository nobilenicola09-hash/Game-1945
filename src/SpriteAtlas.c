#include "SpriteAtlas.h"

static Texture2D gAtlasTexture = {0};
static Rectangle gSpriteRects[SPRITE_COUNT] = {0};

bool Atlas_Load(const char *path)
{
    if (gAtlasTexture.id != 0)
    {
        UnloadTexture(gAtlasTexture);
    }

    gAtlasTexture = LoadTexture(path);
    if (gAtlasTexture.id == 0)
    {
        return false;
    }

    SetTextureFilter(gAtlasTexture, TEXTURE_FILTER_POINT);

    // Inizializza tutti i rettangoli a vuoto
    for (int i = 0; i < SPRITE_COUNT; i++)
    {
        gSpriteRects[i] = (Rectangle){0.0f, 0.0f, 0.0f, 0.0f};
    }

    // =========================================================================
    // SOSTITUISCI QUI LE COORDINATE REALI (x, y, larghezza, altezza) DAL PNG
    // =========================================================================

    // PLAYER SPRITE Vertical
    gSpriteRects[SPRITE_PLAYER_0H] = (Rectangle){305.0f, 112.0f, 56.0f, 52.0f};
    gSpriteRects[SPRITE_PLAYER_1H] = (Rectangle){305.0f, 183.0f, 56.0f, 51.0f};
    gSpriteRects[SPRITE_PLAYER_2H] = (Rectangle){306.0f, 238.0f, 54.0f, 45.0f};

    // PLAYER SPRITE HORIZONTAL
    gSpriteRects[SPRITE_PLAYER_0W] = (Rectangle){6.0f, 405.0f, 57.0f, 52.0f};
    gSpriteRects[SPRITE_PLAYER_1W] = (Rectangle){72.0f, 405.0f, 57.0f, 52.0f};
    gSpriteRects[SPRITE_PLAYER_2W] = (Rectangle){138.0f, 405.0f, 57.0f, 52.0f};

    // BULLET PLAYER
    gSpriteRects[SPRITE_BULLET_PLAYER] = (Rectangle){45.0f, 175.0f, 14.0f, 22.0f};
    // ENEMY BULLET
    gSpriteRects[SPRITE_BULLET_ENEMY] = (Rectangle){82.0f, 213.0f, 11.0f, 11.0f};

    // ENEMY SPRITE
    gSpriteRects[SPRITE_ENEMY_DARK_GREEN] = (Rectangle){5.0f, 468.0f, 29.0f, 30.0f};
    gSpriteRects[SPRITE_ENEMY_WHITE_RED] = (Rectangle){104.0f, 468.0f, 29.0f, 29.0f};
    gSpriteRects[SPRITE_ENEMY_LIGHT_GREEN] = (Rectangle){203.0f, 468.0f, 29.0f, 29.0f};
    gSpriteRects[SPRITE_ENEMY_BLUE] = (Rectangle){302.0f, 468.0f, 29.0f, 29.0f};
    gSpriteRects[SPRITE_BOSS_SHIP] = (Rectangle){472.0f, 313.0f, 35.0f, 172.0f};

    // EXPLOSION SPRITE
    gSpriteRects[SPRITE_EXPLOSION_0] = (Rectangle){10.0f, 305.0f, 57.0f, 58.0f};
    gSpriteRects[SPRITE_EXPLOSION_1] = (Rectangle){76.0f, 305.0f, 56.0f, 58.0f};
    gSpriteRects[SPRITE_EXPLOSION_2] = (Rectangle){140.0f, 305.0f, 58.0f, 58.0f};
    gSpriteRects[SPRITE_EXPLOSION_3] = (Rectangle){205.0f, 305.0f, 58.0f, 58.0f};
    gSpriteRects[SPRITE_EXPLOSION_4] = (Rectangle){270.0f, 305.0f, 58.0f, 58.0f};
    gSpriteRects[SPRITE_EXPLOSION_5] = (Rectangle){336.0f, 305.0f, 58.0f, 58.0f};
    gSpriteRects[SPRITE_EXPLOSION_6] = (Rectangle){402.0f, 305.0f, 56.0f, 58.0f};

    //---BACKGROUND----//
    gSpriteRects[SPRITE_BG_WATER] = (Rectangle){270.0f, 369.0f, 29.0f, 29.0f};
    gSpriteRects[SPRITE_BG_ISLAND_1] = (Rectangle){105.0f, 503.0f, 60.0f, 56.0f};
    gSpriteRects[SPRITE_BG_ISLAND_2] = (Rectangle){171.0f, 503.0f, 60.0f, 56.0f};
    gSpriteRects[SPRITE_BG_ROCK] = (Rectangle){242.0f, 513.0f, 46.0f, 44.0f};

    //---HUD / HEALTHBAR----//
    gSpriteRects[SPRITE_HUD_BAR] = (Rectangle){374.0f, 212.0f, 125.0f, 15.0f};
    gSpriteRects[SPRITE_HUD_LIFE] = gSpriteRects[SPRITE_PLAYER_0W];
    gSpriteRects[SPRITE_HUD_LOGO_1945] = (Rectangle){706.0f, 405.0f, 113.0f, 57.0f};
    gSpriteRects[SPRITE_HUD_SHIELD] = (Rectangle){145.0f, 268.0f, 21.0f, 32.0f};

    //---POWERUPS----//
    gSpriteRects[SPRITE_POWERUP_SHIELD] = gSpriteRects[SPRITE_HUD_SHIELD];

    return true;
}

void Atlas_Unload(void)
{
    if (gAtlasTexture.id != 0)
    {
        UnloadTexture(gAtlasTexture);
        gAtlasTexture.id = 0;
    }
}

Rectangle Atlas_GetRect(SpriteId id)
{
    if (id <= SPRITE_NONE || id >= SPRITE_COUNT)
    {
        return (Rectangle){0.0f, 0.0f, 0.0f, 0.0f};
    }
    return gSpriteRects[id];
}

void Atlas_Draw(SpriteId id, Vector2 position, float scale, Color tint)
{
    if (gAtlasTexture.id == 0)
        return;

    Rectangle src = Atlas_GetRect(id);
    if (src.width <= 0.0f || src.height <= 0.0f)
        return;

    Rectangle dst = {
        position.x,
        position.y,
        src.width * scale,
        src.height * scale};

    DrawTexturePro(gAtlasTexture, src, dst, (Vector2){0.0f, 0.0f}, 0.0f, tint);
}

void Atlas_DrawRect(SpriteId id, Rectangle dest, Color tint)
{
    if (gAtlasTexture.id == 0)
        return;

    Rectangle src = Atlas_GetRect(id);
    if (src.width <= 0.0f || src.height <= 0.0f)
        return;

    DrawTexturePro(gAtlasTexture, src, dest, (Vector2){0.0f, 0.0f}, 0.0f, tint);
}

SpriteAnim Atlas_AnimCreate(const SpriteId *frames, int frameCount, float frameDuration, bool loop)
{
    SpriteAnim anim = {
        .frames = frames,
        .frameCount = (frameCount > 0) ? frameCount : 1,
        .currentIndex = 0,
        .timer = 0.0f,
        .frameDuration = (frameDuration > 0.0f) ? frameDuration : 0.1f,
        .loop = loop,
        .finished = false};
    return anim;
}

void Atlas_AnimUpdate(SpriteAnim *anim, float dt)
{
    if (!anim || anim->finished || anim->frameCount <= 1)
        return;

    anim->timer += dt;
    while (anim->timer >= anim->frameDuration)
    {
        anim->timer -= anim->frameDuration;
        anim->currentIndex++;

        if (anim->currentIndex >= anim->frameCount)
        {
            if (anim->loop)
            {
                anim->currentIndex = 0;
            }
            else
            {
                anim->currentIndex = anim->frameCount - 1;
                anim->finished = true;
                break;
            }
        }
    }
}

void Atlas_AnimDraw(const SpriteAnim *anim, Vector2 position, float scale, Color tint)
{
    if (!anim || !anim->frames)
        return;
    Atlas_Draw(anim->frames[anim->currentIndex], position, scale, tint);
}