#include "HealthBar.h"

void HealthBar_Init(HealthBar *bar, Rectangle barBounds, Rectangle logoBounds, Vector2 livesStartPos, int maxHp, int lives)
{
    if (!bar)
        return;

    bar->barBounds = barBounds;
    bar->logoBounds = logoBounds;
    bar->livesStartPos = livesStartPos;
    bar->lifeSpacing = 26.0f;
    bar->lifeScale = 0.45f;
    bar->maxHp = (maxHp > 0) ? maxHp : 1;
    bar->currentHp = bar->maxHp;
    bar->lives = (lives >= 0) ? lives : 0;
    bar->hasShield = false;
    bar->shieldScale = bar->lifeScale;
    bar->shieldGap = 8.0f;
    bar->fillColor = (Color){0, 175, 65, 255};
    bar->emptyColor = (Color){15, 15, 15, 255};
    bar->barSprite = SPRITE_HUD_BAR;
    bar->lifeSprite = SPRITE_HUD_LIFE;
    bar->logoSprite = SPRITE_HUD_LOGO_1945;
    bar->shieldSprite = SPRITE_POWERUP_SHIELD; 
}

void HealthBar_SetState(HealthBar *bar, int hp, int lives)
{
    if (!bar)
        return;

    if (hp < 0)
        hp = 0;
    if (hp > bar->maxHp)
        hp = bar->maxHp;
    bar->currentHp = hp;
    bar->lives = (lives >= 0) ? lives : 0;
}

void HealthBar_SetShield(HealthBar *bar, bool hasShield)
{
    if (!bar)
        return;

    bar->hasShield = hasShield;
}

void HealthBar_Draw(const HealthBar *bar, int screenWidth, int screenHeight)
{
    if (!bar || bar->maxHp <= 0)
        return;

    // 0. Pannello grigio in basso per tutta la zona HUD
    float hudHeight = 80.0f;
    DrawRectangle(0.0f, (float)screenHeight - hudHeight, (float)screenWidth, hudHeight, (Color){48, 48, 48, 255});

    // 1. Sfondo scuro dentro la barra
    DrawRectangleRec(bar->barBounds, bar->emptyColor);

    // 2. Cornice / sprite della barra dall'atlas
    Atlas_DrawRect(bar->barSprite, bar->barBounds, WHITE);

    // 3. Riempimento verde SOPRA il nero dello sprite, ma DENTRO la cornice grigia
    float ratio = (float)bar->currentHp / (float)bar->maxHp;
    if (ratio < 0.0f)
        ratio = 0.0f;
    if (ratio > 1.0f)
        ratio = 1.0f;

    float padX = 3.0f;
    float padY = 3.0f;
    float innerW = (bar->barBounds.width - padX * 2.0f) * ratio;
    float innerH = bar->barBounds.height - padY * 2.0f;

    if (innerW > 0.0f && innerH > 0.0f)
    {
        Rectangle fillRect = {
            bar->barBounds.x + padX,
            bar->barBounds.y + padY,
            innerW,
            innerH};
        DrawRectangleRec(fillRect, bar->fillColor);
    }

    // 4. Icone delle vite sopra la barra
    for (int i = 0; i < bar->lives; i++)
    {
        Vector2 pos = {
            bar->livesStartPos.x + (float)i * bar->lifeSpacing,
            bar->livesStartPos.y};
        Atlas_Draw(bar->lifeSprite, pos, bar->lifeScale, WHITE);
    }

    // 4b. Icona scudo a 1 hit affianco alle vite
    if (bar->hasShield)
    {
        float shieldX = bar->livesStartPos.x + (float)bar->lives * bar->lifeSpacing + bar->shieldGap;
        Vector2 shieldPos = { shieldX, bar->livesStartPos.y };
        Atlas_Draw(bar->shieldSprite, shieldPos, bar->shieldScale, WHITE);
    }

    // 5. Logo 1945 a destra
    Atlas_DrawRect(bar->logoSprite, bar->logoBounds, WHITE);
}