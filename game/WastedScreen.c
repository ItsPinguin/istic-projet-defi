
#include "WastedScreen.h"
#include <math.h>

void InitWastedScreen(WastedScreen* wasted)
{
    wasted->active = false;
    wasted->timer = 0.0f;
    wasted->duration = 5.0f;
}

void UpdateWastedScreen(WastedScreen* wasted)
{
    if (!wasted->active) return;

    wasted->timer += GetFrameTime();

    if (wasted->timer >= wasted->duration)
    {
        wasted->active = false;
    }
}

void DrawWastedScreen(GameData* game,WastedScreen* wasted)
{
    int counter = 0;
    for (int i = 0; i < game->ballContainer.size; i++) {
        game->ballContainer.balls[i].speed = 150 + game->score * 7.5;
        if (game->ballContainer.balls[i].pos.y > HEIGHT) {
            counter++;
        }
    }
    if (game->gameState != 0 && counter >= game->ballContainer.size) {
        game->gameState = 0;
        wasted->active = true;
        wasted->timer = 0.0f;
    }
    if (!wasted->active) return;

    float fade = wasted->timer / 1.5f;

    if (fade > 1.0f) fade = 1.0f;

    float textAlpha = fade * 255.0f;

    // Gray overlay
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), (Color) { 120, 120, 120, (unsigned char)(fade * 85.0f) });

    // WASTED text
    const char* text = "WASTED";
    int fontSize = GetScreenHeight() / 9;
    int textWidth = MeasureText(text, fontSize);

    // Slight animation
    float scale = 0.8f + 0.2f * fade;

    fontSize = (int)(fontSize * scale);
    textWidth = MeasureText(text, fontSize);
    DrawRectangle(0, GetScreenHeight() / 2 - fontSize / 2, GetScreenWidth(),fontSize, (Color) { 0, 0, 0, (unsigned char)(fade * 105.0f) });

    DrawText(text,GetScreenWidth() / 2 - textWidth / 2,GetScreenHeight() / 2 - fontSize / 2,fontSize,(Color) {210, 0, 0, (unsigned char)textAlpha});
}
