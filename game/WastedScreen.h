#pragma once

#include "BrickbreakerData.h"

#ifndef WASTED_SCREEN_H
#define WASTED_SCREEN_H

#include "raylib.h"

typedef struct WastedScreen {
    bool active;
    float timer;
    float duration;
} WastedScreen;

void InitWastedScreen(WastedScreen* wasted);
void UpdateWastedScreen(WastedScreen* wasted);
void DrawWastedScreen(GameData* game,WastedScreen* wasted);

#endif
