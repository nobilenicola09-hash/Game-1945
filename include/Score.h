#ifndef SCORE_H
#define SCORE_H

#include "raylib.h"

typedef struct ScoreUI
{
    int value;
    Texture2D texture;
    Rectangle labelRect;
    Rectangle digitRects[10];
    Vector2 labelPos;
    Vector2 numberPos;
    float scale;
    float digitSpacing;
} ScoreUI;

void ScoreUI_Init(
    ScoreUI *ui,
    const char *texturePath,
    Rectangle labelRect,
    const Rectangle digitRects[10],
    Vector2 labelPos,
    Vector2 numberPos,
    float scale,
    float digitSpacing
);

void ScoreUI_Unload(ScoreUI *ui);
void ScoreUI_Add(ScoreUI *ui, int points);
void ScoreUI_Reset(ScoreUI *ui);
void ScoreUI_Draw(const ScoreUI *ui);

#endif //SCORE_H