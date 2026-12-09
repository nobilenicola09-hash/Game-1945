#ifndef HEALTHBAR_H
#define HEALTHBAR_H

#include <stdbool.h>
#include "raylib.h"
#include "SpriteAtlas.h"

typedef struct HealthBar
{
    Rectangle barBounds;
    Rectangle logoBounds;
    Vector2 livesStartPos;
    float lifeSpacing;
    float lifeScale;
    int currentHp;
    int maxHp;
    int lives;
    bool hasShield;
    float shieldScale;
    float shieldGap;
    Color fillColor;
    Color emptyColor;
    SpriteId barSprite;
    SpriteId lifeSprite;
    SpriteId logoSprite;
    SpriteId shieldSprite;
} HealthBar;

void HealthBar_Init(HealthBar *bar, Rectangle barBounds, Rectangle logoBounds, Vector2 livesStartPos, int maxHp, int lives);
void HealthBar_SetState(HealthBar *bar, int hp, int lives);
void HealthBar_SetShield(HealthBar *bar, bool hasShield);
void HealthBar_Draw(const HealthBar *bar, int screenWidth, int screenHeight);

#endif //HEALTHBAR_H