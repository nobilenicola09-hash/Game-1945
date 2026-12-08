#ifndef SPRITE_ATLAS_H
#define SPRITE_ATLAS_H

#include "raylib.h"

typedef enum SpriteId
{
    SPRITE_NONE = 0,

    // Player (3 frame di animazione)
    // Horizontal
    SPRITE_PLAYER_0W,
    SPRITE_PLAYER_1W,
    SPRITE_PLAYER_2W,

    // Vertical
    SPRITE_PLAYER_0H,
    SPRITE_PLAYER_1H,
    SPRITE_PLAYER_2H,

    // Proiettili
    SPRITE_BULLET_PLAYER,
    SPRITE_BULLET_ENEMY,

    SPRITE_ENEMY_DARK_GREEN,
    SPRITE_ENEMY_WHITE_RED,
    SPRITE_ENEMY_LIGHT_GREEN,
    SPRITE_ENEMY_BLUE,
    SPRITE_BOSS_SHIP,

    // Esplosioni
    SPRITE_EXPLOSION_0,
    SPRITE_EXPLOSION_1,
    SPRITE_EXPLOSION_2,
    SPRITE_EXPLOSION_3,
    SPRITE_EXPLOSION_4,
    SPRITE_EXPLOSION_5,
    SPRITE_EXPLOSION_6,

    // Island on Background
    SPRITE_BG_ISLAND_1,
    SPRITE_BG_ISLAND_2,
    SPRITE_BG_ROCK,

    // BackGroundWater
    SPRITE_BG_WATER,

    // HUD / HealthBar
    SPRITE_HUD_BAR,
    SPRITE_HUD_LIFE,
    SPRITE_HUD_LOGO_1945,
     SPRITE_HUD_SHIELD,

    // PowerUps
    SPRITE_POWERUP_SHIELD,
  
    
    SPRITE_COUNT
} SpriteId;

typedef struct SpriteAnim
{
    const SpriteId *frames;
    int frameCount;
    int currentIndex;
    float timer;
    float frameDuration;
    bool loop;
    bool finished;
} SpriteAnim;

// Carica la texture una sola volta e imposta i rettangoli dell'atlas
bool Atlas_Load(const char *path);
void Atlas_Unload(void);
Rectangle Atlas_GetRect(SpriteId id);

// Disegna un singolo sprite fisso (con scala) oppure adattato a un Rectangle di destinazione
void Atlas_Draw(SpriteId id, Vector2 position, float scale, Color tint);
void Atlas_DrawRect(SpriteId id, Rectangle dest, Color tint);

// Gestione animazione multi-frame (es. i 3 frame del player)
SpriteAnim Atlas_AnimCreate(const SpriteId *frames, int frameCount, float frameDuration, bool loop);
void Atlas_AnimUpdate(SpriteAnim *anim, float dt);
void Atlas_AnimDraw(const SpriteAnim *anim, Vector2 position, float scale, Color tint);

#endif