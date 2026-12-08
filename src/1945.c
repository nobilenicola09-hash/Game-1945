#include "raylib.h"
#include <stdio.h>
#include <math.h>
#include "PlayerMovment.h"
#include "Bullet.h"
#include "Enemy.h"
#include "CheckCollision.h"
#include "SpriteAtlas.h"
#include "BackGround.h"
#include "HealthBar.h"
#include "Explosion.h"
#include "AudioManager.h"
#include "Score.h"
#include "PowerUp.h"

typedef enum
{
    GAME_PLAYING,
    GAME_OVER
} GameState;

int main(void)
{
    const int screenWidth = 640;
    const int screenHeight = 480;

    InitWindow(screenWidth, screenHeight, "1945");

    AudioManager audio;
    AudioManager_Init(
        &audio,
        "resource/assets/audio/background.mp3",
        "resource/assets/audio/snd_explosion1.wav",
        "resource/assets/audio/snd_explosion2.wav");

    Atlas_Load("resource/1945_atlas.png");

    static const Rectangle scoreDigitRects[10] = {
        {132.0f, 84.0f, 108.0f, 122.0f}, // 0
        {248.0f, 85.0f, 56.0f, 121.0f},  // 1
        {312.0f, 84.0f, 98.0f, 122.0f},  // 2
        {407.0f, 85.0f, 77.0f, 110.0f},  // 3
        {493.0f, 85.0f, 80.0f, 110.0f},  // 4
        {582.0f, 85.0f, 74.0f, 110.0f},  // 5
        {667.0f, 85.0f, 80.0f, 110.0f},  // 6
        {755.0f, 85.0f, 70.0f, 110.0f},  // 7
        {835.0f, 85.0f, 78.0f, 110.0f},  // 8
        {928.0f, 85.0f, 78.0f, 110.0f}   // 9
    };
    Rectangle scoreLabelRect = {84.0f, 545.0f, 664.0f, 123.0f};

    ScoreUI scoreUI;
    ScoreUI_Init(
        &scoreUI,
        "resource/score.png",
        scoreLabelRect,
        scoreDigitRects,
        (Vector2){275.0f, 412.0f},
        (Vector2){275.0f, 432.0f},
        0.16f,
        2.0f);

    static const SpriteId playerIdleFrames[1] = {SPRITE_PLAYER_0H};
    static const SpriteId playerVertFrames[3] = {SPRITE_PLAYER_0H, SPRITE_PLAYER_1H, SPRITE_PLAYER_2H};
    static const SpriteId playerHorizFrames[3] = {SPRITE_PLAYER_0W, SPRITE_PLAYER_1W, SPRITE_PLAYER_2W};

    SpriteAnim animIdle = Atlas_AnimCreate(playerIdleFrames, 1, 0.18f, true);
    SpriteAnim animVert = Atlas_AnimCreate(playerVertFrames, 3, 0.18f, true);
    SpriteAnim animHoriz = Atlas_AnimCreate(playerHorizFrames, 3, 0.18f, true);
    SpriteAnim *currentAnim = &animIdle;

    // PLAYER
    const Vector2 playerStartPos = {320.0f, 380.0f};
    const int playerStartHealth = 3;
    Vector2 PlayerPosition = playerStartPos;
    Vector2 PlayerSize = {28.0f, 28.0f};
    int playerHealth = playerStartHealth;
    float invulnTimer = 0.0f;
    float blinkTimer = 0.0f;
    bool playerDying = false;
    float gameOverTimer = 0.0f;
    bool playerHasShield = false;

    // HEALTH BAR
    HealthBar healthBar;
    HealthBar_Init(
        &healthBar,
        (Rectangle){24.0f, 446.0f, 130.0f, 18.0f},
        (Rectangle){520.0f, 412.0f, 104.0f, 54.0f},
        (Vector2){28.0f, 416.0f},
        playerStartHealth,
        playerHealth);

    // ENEMY & BOSS
    Vector2 EnemySize = {28.0f, 28.0f};
    float enemyHorizontalSpeed = 1.5f;
    float enemySpawnTimer = 0.0f;
    float enemySpawnInterval = 2.0f;
    bool bossSpawned = false;

    // BackGround
    Background bg;
    Background_Init(&bg, SPRITE_BG_WATER, 2.0f, 60.0f);

    SetTargetFPS(60);

    char title[100];
    GameState gameState = GAME_PLAYING;

    PowerUpManager powerUpManager;
    PowerUpManager_Init(&powerUpManager, screenWidth, screenHeight, 8.0f);

    EnemyPool enemyPool;
    EnemyPool_Init(&enemyPool);

    BulletPool bulletPool;
    BulletPool_Init(&bulletPool);

    BulletPool bulletenemyPool;
    BulletPool_Init(&bulletenemyPool);

    ExplosionPool explosionPool;
    ExplosionPool_Init(&explosionPool);

    // Primo nemico fuori dallo schermo in alto
    Vector2 firstPos = {
        (float)GetRandomValue(0, screenWidth - (int)EnemySize.x),
        -32.0f};

    Vector2 firstSpeed = {
        (GetRandomValue(0, 1) == 0) ? enemyHorizontalSpeed : -enemyHorizontalSpeed,
        0.0f};

    EnemyPool_Spawn(&enemyPool, firstPos, firstSpeed, EnemySize, 1);

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        AudioManager_Update(&audio);

        // Update
        if (gameState == GAME_PLAYING)
        {
            Background_Update(&bg, dt, screenWidth, screenHeight);
            HealthBar_SetState(&healthBar, playerHealth, playerHealth);
            HealthBar_SetShield(&healthBar, playerHasShield);

            Vector2 prevPlayerPos = PlayerPosition;
            Rectangle src = Atlas_GetRect(currentAnim->frames[currentAnim->currentIndex]);

            Vector2 playerDrawSize = PlayerSize;
            float playerScale = 1.0f;

            if (src.width > 0.0f && src.height > 0.0f)
            {
                float scaleX = PlayerSize.x / src.width;
                float scaleY = PlayerSize.y / src.height;
                playerScale = (scaleX < scaleY) ? scaleX : scaleY;
                playerScale *= 2.0f;

                playerDrawSize.x = src.width * playerScale;
                playerDrawSize.y = src.height * playerScale;
            }

            if (!playerDying)
            {
                UpdatePlayerMovement(&PlayerPosition, PlayerSize, playerDrawSize, 2.0f, &bulletPool, playerHealth, screenHeight, screenWidth);

                float dx = fabsf(PlayerPosition.x - prevPlayerPos.x);
                float dy = fabsf(PlayerPosition.y - prevPlayerPos.y);

                SpriteAnim *nextAnim = &animIdle;
                if (dx > 0.01f && dx >= dy)
                {
                    nextAnim = &animHoriz;
                }
                else if (dy > 0.01f)
                {
                    nextAnim = &animVert;
                }

                if (nextAnim != currentAnim)
                {
                    currentAnim = nextAnim;
                    currentAnim->currentIndex = 0;
                    currentAnim->timer = 0.0f;
                }

                Atlas_AnimUpdate(currentAnim, dt);

                // Spawn del Boss a 100 punti (una volta sola)
                if (!bossSpawned && scoreUI.value >= 100)
                {
                    Vector2 bossSize = {56.0f, 96.0f};
                    Vector2 bossPos = {
                        (screenWidth - bossSize.x) * 0.5f,
                        -bossSize.y};
                    Vector2 bossSpeed = {2.0f, 0.0f};

                    if (EnemyPool_SpawnBoss(&enemyPool, bossPos, bossSpeed, bossSize))
                    {
                        bossSpawned = true;
                    }
                }

                enemySpawnTimer += dt;
                if (enemySpawnTimer >= enemySpawnInterval)
                {
                    enemySpawnTimer = 0.0f;

                    Vector2 spawnPos = {
                        (float)GetRandomValue(0, screenWidth - (int)EnemySize.x),
                        -32.0f};

                    Vector2 spawnSpeed = {
                        (GetRandomValue(0, 1) == 0) ? enemyHorizontalSpeed : -enemyHorizontalSpeed,
                        0.0f};

                    EnemyPool_Spawn(&enemyPool, spawnPos, spawnSpeed, EnemySize, 100);
                }

                BulletPool_Update(&bulletPool, screenHeight);
                EnemyPool_Update(&enemyPool, &bulletenemyPool, screenWidth, screenHeight);
                BulletPool_Update(&bulletenemyPool, screenHeight);
                PowerUpManager_Update(&powerUpManager, dt);

                CheckCollisions(&bulletPool, &bulletenemyPool, &enemyPool, &powerUpManager, PlayerPosition, PlayerSize, &playerHealth, &playerHasShield, &invulnTimer, &explosionPool, &audio, &scoreUI);

                if (invulnTimer > 0.0f)
                {
                    invulnTimer -= dt;
                    if (invulnTimer < 0.0f)
                        invulnTimer = 0.0f;
                    blinkTimer += dt;
                }
                else
                {
                    blinkTimer = 0.0f;
                }

                if (playerHealth <= 0)
                {
                    playerHealth = 0;
                    playerDying = true;
                    gameOverTimer = 7 * 0.07f; // Durata esatta dei 7 frame (0.49s)
                    ExplosionPool_Spawn(
                        &explosionPool,
                        (Vector2){PlayerPosition.x + playerDrawSize.x * 0.5f, PlayerPosition.y + playerDrawSize.y * 0.5f},
                        1.1f,
                        0.07f);
                    AudioManager_PlayPlayerExplosion(&audio);
                    EnemyPool_Init(&enemyPool);
                    BulletPool_Init(&bulletPool);
                    BulletPool_Init(&bulletenemyPool);
                }
            }

            ExplosionPool_Update(&explosionPool, dt);

            if (playerDying)
            {
                gameOverTimer -= dt;
                if (gameOverTimer <= 0.0f)
                {
                    gameOverTimer = 0.0f;
                    playerDying = false;
                    gameState = GAME_OVER;
                    AudioManager_StopMusic(&audio);
                }
            }
        }
        else if (gameState == GAME_OVER)
        {
                       if (IsKeyPressed(KEY_R))
            {
                PlayerPosition = playerStartPos;
                playerHealth = playerStartHealth;
                playerHasShield = false;
                invulnTimer = 0.0f;
                blinkTimer = 0.0f;
                playerDying = false;
                gameOverTimer = 0.0f;
                enemySpawnTimer = 0.0f;
                bossSpawned = false;
                ScoreUI_Reset(&scoreUI);
                PowerUpManager_Reset(&powerUpManager);

                currentAnim = &animIdle;
                currentAnim->currentIndex = 0;
                currentAnim->timer = 0.0f;

                EnemyPool_Init(&enemyPool);
                BulletPool_Init(&bulletPool);
                BulletPool_Init(&bulletenemyPool);
                ExplosionPool_Init(&explosionPool);

                Vector2 restartPos = {
                    (float)GetRandomValue(0, screenWidth - (int)EnemySize.x),
                    -32.0f};
                Vector2 restartSpeed = {
                    (GetRandomValue(0, 1) == 0) ? enemyHorizontalSpeed : -enemyHorizontalSpeed,
                    0.0f};
                EnemyPool_Spawn(&enemyPool, restartPos, restartSpeed, EnemySize, 1);

                HealthBar_SetState(&healthBar, playerHealth, playerHealth);
                HealthBar_SetShield(&healthBar, false);
                AudioManager_RestartMusic(&audio);
                gameState = GAME_PLAYING;
            }
        }

        sprintf(title, "1945 - HP: %d", playerHealth);
        SetWindowTitle(title);

        // Draw
        BeginDrawing();
        ClearBackground(BLACK);
        Background_Draw(&bg, screenWidth, screenHeight);

        if (gameState == GAME_PLAYING)
        {
            bool drawPlayer = !playerDying;
            if (drawPlayer && invulnTimer > 0.0f)
            {
                int phase = (int)(blinkTimer / 0.1f);
                drawPlayer = (phase % 2 == 0);
            }

            if (drawPlayer)
            {
                Rectangle src = Atlas_GetRect(currentAnim->frames[currentAnim->currentIndex]);
                if (src.width > 0.0f && src.height > 0.0f)
                {
                    float scaleX = PlayerSize.x / src.width;
                    float scaleY = PlayerSize.y / src.height;
                    float scale = (scaleX < scaleY) ? scaleX : scaleY;
                    scale *= 2.0f;

                    Vector2 drawPos = {
                        (float)(int)PlayerPosition.x,
                        (float)(int)PlayerPosition.y};

                    Atlas_AnimDraw(currentAnim, drawPos, scale, WHITE);
                }
            }

            BulletPool_Draw(&bulletPool, SPRITE_BULLET_PLAYER);
            EnemyPool_Draw(&enemyPool);
            BulletPool_Draw(&bulletenemyPool, SPRITE_BULLET_ENEMY);
            PowerUpManager_Draw(&powerUpManager, SPRITE_POWERUP_SHIELD);
            ExplosionPool_Draw(&explosionPool);
            HealthBar_Draw(&healthBar, screenWidth, screenHeight);
            ScoreUI_Draw(&scoreUI);
        }

        else if (gameState == GAME_OVER)
        {
            const char *gameOverText = "GAME OVER";
            int fontSize = 48;
            int textWidth = MeasureText(gameOverText, fontSize);
            DrawText(
                gameOverText,
                (screenWidth - textWidth) / 2,
                (screenHeight - fontSize) / 2 - 24,
                fontSize,
                RED);

            const char *restartText = "Premi R per riavviare";
            int restartFontSize = 20;
            int restartWidth = MeasureText(restartText, restartFontSize);
            DrawText(
                restartText,
                (screenWidth - restartWidth) / 2,
                (screenHeight - restartFontSize) / 2 + 34,
                restartFontSize,
                RAYWHITE);
           
            }

        EndDrawing();
    }

    ScoreUI_Unload(&scoreUI);
    Atlas_Unload();
    AudioManager_Unload(&audio);
    CloseWindow();
    return 0;
}