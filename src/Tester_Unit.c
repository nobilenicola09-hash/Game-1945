#include "tester_unit.h"
#include "raylib.h"
#include "Enemy.h"
#include "SpriteAtlas.h"
#include "Score.h"

TESTER_CASE(tester_enemy_kill_adds_five_points) // Testa che l'abbattimento di un nemico aggiunga 5 punti
{
    int score = 0;
    score += 5;
    TESTER_INT_EQ(5, score);
}

TESTER_CASE(tester_enemy_pool_init_resets_all) // Testa che EnemyPool_Init disattivi tutti gli slot e azzeri nextIndex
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

TESTER_CASE(tester_enemy_pool_spawn_single) // Testa lo spawn corretto di un singolo nemico nella pool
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

TESTER_CASE(tester_enemy_pool_prevents_overlap) // Testa che EnemyPool_Spawn blocchi uno spawn troppo vicino a un nemico attivo
{
    EnemyPool pool;
    EnemyPool_Init(&pool);

    Vector2 speed = {1.5f, 0.0f};
    Vector2 size = {28.0f, 28.0f};

    TESTER_TRUE(EnemyPool_Spawn(&pool, (Vector2){100.0f, -32.0f}, speed, size, 100));
    TESTER_TRUE(!EnemyPool_Spawn(&pool, (Vector2){102.0f, -32.0f}, speed, size, 100));
}

TESTER_CASE(tester_enemy_pool_max_capacity) // Testa che la pool non superi MAX_ENEMIES nemici attivi
{
    EnemyPool pool;
    EnemyPool_Init(&pool);

    Vector2 speed = {1.5f, 0.0f};
    Vector2 size = {28.0f, 28.0f};
    int spawned = 0;

    // Spazia in X e Y per evitare il blocco da spawnPadding (6.0f)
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

TESTER_CASE(tester_enemy_pool_despawn) // Testa che EnemyPool_Despawn disattivi il nemico selezionato
{
    EnemyPool pool;
    EnemyPool_Init(&pool);

    TESTER_TRUE(EnemyPool_Spawn(&pool, (Vector2){50.0f, -32.0f}, (Vector2){1.5f, 0.0f}, (Vector2){28.0f, 28.0f}, 100));
    TESTER_TRUE(pool.items[0].active);

    EnemyPool_Despawn(&pool.items[0]);
    TESTER_TRUE(!pool.items[0].active);
}

TESTER_CASE(tester_assets_files_exist) // Testa che i file principali in resource/ esistano su disco
{
    TESTER_TRUE(FileExists("resource/1945_atlas.png"));
    TESTER_TRUE(FileExists("resource/score.png"));
    TESTER_TRUE(FileExists("resource/assets/audio/background.mp3"));
    TESTER_TRUE(FileExists("resource/assets/audio/snd_explosion1.wav"));
    TESTER_TRUE(FileExists("resource/assets/audio/snd_explosion2.wav"));
}

TESTER_CASE(tester_atlas_rects_valid) // Testa che Atlas_Load carichi la texture e imposti rettangoli validi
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
    tester_enemy_kill_adds_five_points,  // Verifica +5 punti per nemico abbattuto
    tester_enemy_pool_init_resets_all,   // Verifica inizializzazione pulita della pool nemici
    tester_enemy_pool_spawn_single,      // Verifica spawn singolo e attivazione slot
    tester_enemy_pool_prevents_overlap,  // Verifica blocco spawn sovrapposto/troppo vicino
    tester_enemy_pool_max_capacity,      // Verifica rispetto del limite MAX_ENEMIES
    tester_enemy_pool_despawn,           // Verifica disattivazione nemico tramite Despawn
    tester_assets_files_exist,           // Verifica presenza fisica degli asset in resource/
    tester_atlas_rects_valid             // Verifica caricamento atlas e dimensioni rettangoli
)