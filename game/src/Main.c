/*******************************************************************************************
*
*   This game has been created using raylib (www.raylib.com)
*   raylib is licensed under an unmodified zlib/libpng license (View raylib.h for details)
*
*   Copyright (c) 2021 Ramon Santamaria (@raysan5)
*
********************************************************************************************/

/**
*  Projet 1 DEFI
*     Nom prénom : McNamara Martin
*     Nom prénom : de Chauvigny de Blot Yann
*     Numéro binôme sur Moodle : 
*/


#include "Constant.h"
#include "raylib.h"
#include "raymath.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "ArduinoComP1DEFI.h"
#include "BrickbreakerData.h"
#include "DrawingFunctions.h"
#include "GeometryIntersection.h"
#include "GameLogic.h"
#include "Button.h"
#include "AssetsManager.h"
#include "Input.h"
#include "IR.h"
#include "WastedScreen.h"
#include "UpdateFunctions.h"
//----------------------------------------------------------------------------------
// Fonction main
//----------------------------------------------------------------------------------


int main(void)
{
	//--------------------------------------------------------------------------------------
	// Initialization (code exécuté une fois au début du programme)
	//--------------------------------------------------------------------------------------
	InitWindow(WIDTH, HEIGHT, "Projet 1 DEFI - Martine - Yann");
	InitAudioDevice();      // Initialize audio device
	SetTargetFPS(60);       // Set our game to run at 60 frames-per-second
	GameData game = createGame();

	int curseur[2] = { 0,0 };
	int selectedSlot = 0;
	int cursorSlot = 0;
	long lastInputTime = clock();
	//Paddle
	game.paddle.circleRadius = game.paddle.box.dimension.y;
	float padInputMovement = 0;

	int isScreenFading = 0;
	int screenFadingIncrement = 255;

	
	AssetsPack voiturePack = {
		.padTexture = &game.assetsRepository.textures[5],
		.ballTexture = &game.assetsRepository.textures[7],
		.reboundSound = &game.assetsRepository.sounds[0]
	};
	ChangeAssetsPack(&game, &voiturePack);
	
	int isHitboxShown = 1;
	int isIROn = 1;
	RenderTexture2D target = LoadRenderTexture(WIDTH, HEIGHT);
	Shader shader = LoadShader(0, "assets/shaders/bloom.fs");

	Button buttonSettingArray[NUMBER_OF_BUTTON_SETTINGS] = {0,0};
	Button ButtonArray[2]= {0,0};
	Rectangle returnArrowRect = { .x = WIDTH / 32, .y = HEIGHT / 42,.width = WIDTH / 16, .height = HEIGHT / 64 };
	Triangle returnArrowTriangle = { (Vector2) { WIDTH / 32, HEIGHT / 16 }, (Vector2) { WIDTH / 32, 0 }, (Vector2) { WIDTH / 64, HEIGHT / 32 } };
	CreateButtonArray(&game, buttonSettingArray, ButtonArray, &isHitboxShown, &isIROn);
	float wastedTimer = 0.0f;
	int isWasted = 0;
	WastedScreen wasted;
	InitWastedScreen(&wasted);
	//--------------------------------------------------------------------------------------
	// Game loop principale (code exécuté à chaque frame (60 fois par secondes))
	//--------------------------------------------------------------------------------------
	while (!WindowShouldClose())    // Detect window close button or ESC key
	{
		UpdateWastedScreen(&wasted);
		SetMouseCursor(MOUSE_CURSOR_DEFAULT);
		if (game.menu== "Start") {
			updateStart(&game, ButtonArray, &isScreenFading);
		}
		if (game.menu== "Pause") {
			updatePause(&game, &cursorSlot, &lastInputTime);
		}
		else if (game.menu=="Jeu") {
			updateJeu(&game, padInputMovement, isIROn, &voiturePack, ButtonArray);
		}
		BeginDrawing();
		{
			ClearBackground(BLACK);
			if (game.menu =="Settings"){
				ClearBackground(WHITE);
				manageArrow(&returnArrowTriangle, &returnArrowRect, &game.menu, &game.lastMenu, &game.timeSinceLastMenuChange);
				for (int i = 0; i < NUMBER_OF_BUTTON_SETTINGS; i++){
					ChangeSettingsWithButton(&buttonSettingArray[i], &game.timeSinceLastMenuChange);
					drawButton(&buttonSettingArray[i]);
				}
			}
			if (game.menu == "Jeu" || game.menu== "Pause") {
				DrawTheJeu(&game, shader, target, buttonSettingArray, ButtonArray, cursorSlot);
				manageArrow(&returnArrowTriangle, &returnArrowRect, &game.menu, &game.lastMenu, &game.timeSinceLastMenuChange);

			}
			else if (game.menu =="Start") {
				ClearBackground(WHITE);
				drawButton(&ButtonArray[1]);
				drawButtonRotating(&ButtonArray[0]);
			}
			Fading(&isScreenFading, &screenFadingIncrement);
			DrawWastedScreen(&game, &wasted);
		}
		EndDrawing();
	}
	UnloadAllAssets(&game.assetsRepository);
	closeArduinoConnection(game.sCom);
	CloseAudioDevice();
	CloseWindow();
	return 0;
}
