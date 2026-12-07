cmake_minimum_required(VERSION 4.0)
project(Game1945 LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# --- Eseguibile gioco ---
add_executable(Game1945
    src/1945.c
    src/AudioManager.c
    src/BackGround.c
    src/Bullet.c
    src/CheckCollision.c
    src/Enemy.c
    src/Explosion.c
    src/HealthBar.c
    src/PlayerMovment.c
    src/Score.c
    src/SpriteAtlas.c
)

target_include_directories(Game1945 PRIVATE include)
target_link_directories(Game1945 PRIVATE lib)
target_link_libraries(Game1945 PRIVATE raylibdll)

add_custom_command(TARGET Game1945 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_SOURCE_DIR}/lib/raylib.dll"
            "$<TARGET_FILE_DIR:Game1945>"
)

add_custom_command(TARGET Game1945 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_SOURCE_DIR}/resource"
            "$<TARGET_FILE_DIR:Game1945>/resource"
)

# --- Eseguibile  tester ---
add_executable(Game1945Tester
    src/Tester_Unit.c
    src/AudioManager.c
    src/BackGround.c
    src/Bullet.c
    src/CheckCollision.c
    src/Enemy.c
    src/Explosion.c
    src/HealthBar.c
    src/PlayerMovment.c
    src/Score.c
    src/SpriteAtlas.c
)

target_include_directories(Game1945Tester PRIVATE include)
target_link_directories(Game1945Tester PRIVATE lib)
target_link_libraries(Game1945Tester PRIVATE raylibdll)

add_custom_command(TARGET Game1945Tester POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_SOURCE_DIR}/lib/raylib.dll"
            "$<TARGET_FILE_DIR:Game1945Tester>"
)

add_custom_command(TARGET Game1945Tester POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_SOURCE_DIR}/resource"
            "$<TARGET_FILE_DIR:Game1945Tester>/resource"
)