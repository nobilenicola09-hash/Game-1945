#include "PowerUp.h"

void PowerUpManager_Init(PowerUpManager *manager, int screenWidth, int screenHeight, float spawnInterval) {
    if (!manager) return;

    manager->screenWidth = screenWidth;
    manager->screenHeight = screenHeight;
    manager->spawnInterval = spawnInterval;
    PowerUpManager_Reset(manager);
}

void PowerUpManager_Reset(PowerUpManager *manager) {
    if (!manager) return;

    manager->spawnTimer = 0.0f;
    for (int i = 0; i < MAX_POWERUPS; i++) {
        manager->items[i].active = false;
        manager->items[i].type = POWERUP_NONE;
        manager->items[i].position = (Vector2){ 0.0f, 0.0f };
        manager->items[i].speedY = 0.0f;
        manager->items[i].radius = 16.0f;
        manager->items[i].scale = 1.0f;
    }
}

void PowerUpManager_Spawn(PowerUpManager *manager, PowerUpType type) {
    if (!manager) return;

    for (int i = 0; i < MAX_POWERUPS; i++) {
        if (!manager->items[i].active) {
            int margin = 40;
            int minX = margin;
            int maxX = (manager->screenWidth > margin * 2) ? (manager->screenWidth - margin) : margin;

            manager->items[i].active = true;
            manager->items[i].type = type;
            manager->items[i].position = (Vector2){
                (float)GetRandomValue(minX, maxX),
                -32.0f
            };
            manager->items[i].speedY = 120.0f;
            manager->items[i].radius = 18.0f;
            manager->items[i].scale = 1.0f;
            return;
        }
    }
}

void PowerUpManager_Update(PowerUpManager *manager, float dt) {
    if (!manager) return;

    manager->spawnTimer += dt;
    if (manager->spawnTimer >= manager->spawnInterval) {
        manager->spawnTimer = 0.0f;
        PowerUpManager_Spawn(manager, POWERUP_SHIELD);
    }

    for (int i = 0; i < MAX_POWERUPS; i++) {
        PowerUp *p = &manager->items[i];
        if (!p->active) continue;

        p->position.y += p->speedY * dt;

        // Se esce dal fondo dello schermo, disattiva
        if (p->position.y - p->radius > (float)manager->screenHeight) {
            p->active = false;
            p->type = POWERUP_NONE;
        }
    }
}

void PowerUpManager_Draw(const PowerUpManager *manager, SpriteId spriteId) {
    if (!manager) return;

    Rectangle src = Atlas_GetRect(spriteId);

    for (int i = 0; i < MAX_POWERUPS; i++) {
        const PowerUp *p = &manager->items[i];
        if (!p->active) continue;

        float drawW = src.width * p->scale;
        float drawH = src.height * p->scale;

        Rectangle dest = {
            p->position.x - drawW * 0.5f,
            p->position.y - drawH * 0.5f,
            drawW,
            drawH
        };

        Atlas_DrawRect(spriteId, dest, WHITE);
    }
}