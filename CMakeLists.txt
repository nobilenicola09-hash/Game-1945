cmake_minimum_required(VERSION 4.0)
project(Game1945 LANGUAGES C)

if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>DLL")
endif()

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(COMMON_SOURCES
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
    src/PowerUp.c
)

#Eseguibile gioco
add_executable(Game1945
    src/1945.c
    ${COMMON_SOURCES}
)

#Eseguibile tester
add_executable(Game1945Tester
    src/Tester_Unit.c
    ${COMMON_SOURCES}
)

foreach(target IN ITEMS Game1945 Game1945Tester)
    target_include_directories(${target} PRIVATE include)
    target_link_directories(${target} PRIVATE lib)

    if(WIN32)
        target_link_libraries(${target} PRIVATE raylib winmm gdi32 opengl32)
    else()
        target_link_libraries(${target} PRIVATE raylib)
    endif()

    add_custom_command(TARGET ${target} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${CMAKE_SOURCE_DIR}/lib/raylib.dll"
                "$<TARGET_FILE_DIR:${target}>"
    )

    add_custom_command(TARGET ${target} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
                "${CMAKE_SOURCE_DIR}/resource"
                "$<TARGET_FILE_DIR:${target}>/resource"
    )
endforeach()