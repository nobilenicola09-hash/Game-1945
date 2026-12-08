#ifndef POWERUP_H
#define POWERUP_H

#include <stdbool.h>
#include "raylib.h"
#include "SpriteAtlas.h"

#define MAX_POWERUPS 8

typedef enum {
    POWERUP_NONE = 0,
    POWERUP_SHIELD
} PowerUpType;

typedef struct {
    bool active;
    PowerUpType type;
    Vector2 position;  
    float speedY;       
    float radius;      
    float scale;       
} PowerUp;

typedef struct {
    PowerUp items[MAX_POWERUPS];
    float spawnTimer;
    float spawnInterval;
    int screenWidth;
    int screenHeight;
} PowerUpManager;

// Inizializza il gestore dei power-up
void PowerUpManager_Init(PowerUpManager *manager, int screenWidth, int screenHeight, float spawnInterval);

// Resetta tutti i power-up attivi (utile a inizio partita / restart)
void PowerUpManager_Reset(PowerUpManager *manager);

// Spawna un singolo power-up in una X casuale in alto
void PowerUpManager_Spawn(PowerUpManager *manager, PowerUpType type);

// Aggiorna timer di spawn, discesa e disattivazione fuori schermo
void PowerUpManager_Update(PowerUpManager *manager, float dt);

// Disegna i power-up attivi usando il rettangolo dell'atlas
void PowerUpManager_Draw(const PowerUpManager *manager, SpriteId spriteId);

#endif // POWERUP_H