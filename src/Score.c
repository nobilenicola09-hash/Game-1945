#include "Score.h"
#include <stdio.h>
#include <string.h>

void ScoreUI_Init(
    ScoreUI *ui,
    const char *texturePath,
    Rectangle labelRect,
    const Rectangle digitRects[10],
    Vector2 labelPos,
    Vector2 numberPos,
    float scale,
    float digitSpacing
)
{
    if (ui == NULL) return;

    ui->value = 0;
    ui->texture = LoadTexture(texturePath);
    if (ui->texture.id != 0)
    {
        SetTextureFilter(ui->texture, TEXTURE_FILTER_POINT);
    }

    ui->labelRect = labelRect;
    ui->labelPos = labelPos;
    ui->numberPos = numberPos;
    ui->scale = scale;
    ui->digitSpacing = digitSpacing;

    for (int i = 0; i < 10; i++)
    {
        ui->digitRects[i] = digitRects[i];
    }
}

void ScoreUI_Unload(ScoreUI *ui)
{
    if (ui == NULL) return;
    if (ui->texture.id != 0)
    {
        UnloadTexture(ui->texture);
        ui->texture.id = 0;
    }
}

void ScoreUI_Add(ScoreUI *ui, int points)
{
    if (ui == NULL || points <= 0) return;
    ui->value += points;
}

void ScoreUI_Reset(ScoreUI *ui)
{
    if (ui == NULL) return;
    ui->value = 0;
}

void ScoreUI_Draw(const ScoreUI *ui)
{
    if (ui == NULL || ui->texture.id == 0) return;

    // Disegna "SCORE:" da score.png
    if (ui->labelRect.width > 0.0f && ui->labelRect.height > 0.0f)
    {
        Rectangle labelDst = {
            (float)(int)ui->labelPos.x,
            (float)(int)ui->labelPos.y,
            ui->labelRect.width * ui->scale,
            ui->labelRect.height * ui->scale
        };
        DrawTexturePro(ui->texture, ui->labelRect, labelDst, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
    }

    // Converte il punteggio in cifre e calcola la larghezza totale reale
    char buffer[16];
    snprintf(buffer, sizeof(buffer), "%d", ui->value);
    int len = (int)strlen(buffer);

    float totalWidth = 0.0f;
    for (int i = 0; i < len; i++)
    {
        char c = buffer[i];
        if (c >= '0' && c <= '9')
        {
            Rectangle dSrc = ui->digitRects[c - '0'];
            float w = (dSrc.width > 0.0f) ? (dSrc.width * ui->scale) : (16.0f * ui->scale);
            totalWidth += w;
            if (i < len - 1) totalWidth += ui->digitSpacing;
        }
    }

    // Centra le cifre sotto la scritta SCORE:
    float labelWidth = (ui->labelRect.width > 0.0f) ? (ui->labelRect.width * ui->scale) : 0.0f;
    float startX = (labelWidth > 0.0f)
        ? (ui->labelPos.x + (labelWidth - totalWidth) * 0.5f)
        : ui->numberPos.x;

    float cursorX = startX;
    for (int i = 0; i < len; i++)
    {
        char c = buffer[i];
        if (c >= '0' && c <= '9')
        {
            int digit = c - '0';
            Rectangle dSrc = ui->digitRects[digit];
            float w = (dSrc.width > 0.0f) ? (dSrc.width * ui->scale) : (16.0f * ui->scale);
            Rectangle dst = {
                (float)(int)cursorX,
                (float)(int)ui->numberPos.y,
                w,
                dSrc.height * ui->scale
            };
            DrawTexturePro(ui->texture, dSrc, dst, (Vector2){0.0f, 0.0f}, 0.0f, WHITE);
            cursorX += w + ui->digitSpacing;
        }
    }
}