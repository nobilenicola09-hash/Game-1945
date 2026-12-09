#ifndef BACKGROUND_H
#define BACKGROUND_H

#include "raylib.h"
#include <stdbool.h>
#include "SpriteAtlas.h"

#define MAX_BG_PROPS 3

typedef struct {
    Vector2 pos;
    float scale;
    SpriteId sprite;
    bool active;
} BgProp;

typedef struct {
    SpriteId waterSprite;
    float tileScale;
    float scrollSpeed;
    float scrollOffsetY;

    BgProp props[MAX_BG_PROPS];
    float spawnTimer;
    float spawnInterval;
} Background;

void Background_Init(Background *bg, SpriteId waterSprite, float tileScale, float scrollSpeed);
void Background_Update(Background *bg, float dt, int screenWidth, int screenHeight);
void Background_Draw(const Background *bg, int screenWidth, int screenHeight);

#endif //BACKGROUND_H