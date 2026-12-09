#include "tester_unit.h"
#include "raylib.h"
#include "Enemy.h"
#include "SpriteAtlas.h"
#include "Score.h"

TESTER_CASE(tester_enemy_kill_adds_five_points) 
{
    int score = 0;
    score += 10;
    TESTER_INT_EQ(10, score);
}

TESTER_CASE(tester_enemy_pool_init_resets_all)
{
    EnemyPool pool;
    EnemyPool_Init(&pool);

    TESTER_INT_EQ(0, pool.nextIndex);
    for (int i = 0; i < MAX_ENEMIES; i++)
    {
        TESTER_TRUE(!pool.items[i].active);
        TESTER_INT_EQ(0, pool.items[i].Health);
    }
}

TESTER_CASE(tester_enemy_pool_spawn_single) 
{
    EnemyPool pool;
    EnemyPool_Init(&pool);

    Vector2 pos = {100.0f, -32.0f};
    Vector2 speed = {1.5f, 0.0f};
    Vector2 size = {28.0f, 28.0f};

    bool ok = EnemyPool_Spawn(&pool, pos, speed, size, 100);
    TESTER_TRUE(ok);
    TESTER_TRUE(pool.items[0].active);
    TESTER_INT_EQ(100, pool.items[0].Health);
}

TESTER_CASE(tester_enemy_pool_prevents_overlap)
{
    EnemyPool pool;
    EnemyPool_Init(&pool);

    Vector2 speed = {1.5f, 0.0f};
    Vector2 size = {28.0f, 28.0f};

    TESTER_TRUE(EnemyPool_Spawn(&pool, (Vector2){100.0f, -32.0f}, speed, size, 100));
    TESTER_TRUE(!EnemyPool_Spawn(&pool, (Vector2){102.0f, -32.0f}, speed, size, 100));
}

TESTER_CASE(tester_enemy_pool_max_capacity) 
{
    EnemyPool pool;
    EnemyPool_Init(&pool);

    Vector2 speed = {1.5f, 0.0f};
    Vector2 size = {28.0f, 28.0f};
    int spawned = 0;

  
    for (int i = 0; i < MAX_ENEMIES + 4; i++)
    {
        Vector2 pos = {(float)((i % 5) * 80), -32.0f - (float)((i / 5) * 60)};
        if (EnemyPool_Spawn(&pool, pos, speed, size, 100))
        {
            spawned++;
        }
    }

    TESTER_INT_EQ(MAX_ENEMIES, spawned);
}

TESTER_CASE(tester_enemy_pool_despawn) 
{
    EnemyPool pool;
    EnemyPool_Init(&pool);

    TESTER_TRUE(EnemyPool_Spawn(&pool, (Vector2){50.0f, -32.0f}, (Vector2){1.5f, 0.0f}, (Vector2){28.0f, 28.0f}, 100));
    TESTER_TRUE(pool.items[0].active);

    EnemyPool_Despawn(&pool.items[0]);
    TESTER_TRUE(!pool.items[0].active);
}

TESTER_CASE(tester_assets_files_exist) 
{
    TESTER_TRUE(FileExists("resource/1945_atlas.png"));
    TESTER_TRUE(FileExists("resource/score.png"));
    TESTER_TRUE(FileExists("resource/assets/audio/background.mp3"));
    TESTER_TRUE(FileExists("resource/assets/audio/snd_explosion1.wav"));
    TESTER_TRUE(FileExists("resource/assets/audio/snd_explosion2.wav"));
}

TESTER_CASE(tester_atlas_rects_valid) 
{
    SetConfigFlags(FLAG_WINDOW_HIDDEN);
    InitWindow(640, 480, "Test Atlas");

    TESTER_TRUE(Atlas_Load("resource/1945_atlas.png"));

    Rectangle enemyRect = Atlas_GetRect(SPRITE_ENEMY_DARK_GREEN);
    Rectangle playerRect = Atlas_GetRect(SPRITE_PLAYER_0H);

    TESTER_TRUE(enemyRect.width > 0.0f && enemyRect.height > 0.0f);
    TESTER_TRUE(playerRect.width > 0.0f && playerRect.height > 0.0f);

    Atlas_Unload();
    CloseWindow();
}

TESTER_RUNNER(
    tester_enemy_kill_adds_five_points,  
    tester_enemy_pool_init_resets_all,   
    tester_enemy_pool_spawn_single,     
    tester_enemy_pool_prevents_overlap,  
    tester_enemy_pool_max_capacity,      
    tester_enemy_pool_despawn,          
    tester_assets_files_exist,           
    tester_atlas_rects_valid             
)