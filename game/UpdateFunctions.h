#pragma once
#include "BrickbreakerData.h"
#include "Button.h"
#include "IR.h"
#include "GameLogic.h"

void updateJeu(GameData* game, double padInputMovement, int isIROn, AssetsPack* voiturePack, Button* ButtonArray);
void updatePause(GameData* game, int* cursorSlot, int* lastInputTime);
void updateStart(GameData* game, Button* ButtonArray, int* isScreenFading);