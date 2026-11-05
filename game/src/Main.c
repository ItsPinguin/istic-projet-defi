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
#define HEIGHT 800
#define WIDTH 600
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


//----------------------------------------------------------------------------------
// Fonction main
//----------------------------------------------------------------------------------

// TODO MOVE AWAY
Rectangle getRect(int i, int j) {
	return (Rectangle){ 
		WIDTH * (0.231 + i * 2.15 / 12 ) ,
			HEIGHT * (0.223 + j * 1.05 / 17),
			WIDTH * 2 / 12,
			HEIGHT * 1.025 / 17 };
}

// TODO MOVE AWAY
Vector2 getPos(int i, int j) {
	return (Vector2) {
		WIDTH* (0.231 + i * 2.15 / 12),
			HEIGHT* (0.223 + j * 1.05 / 17)
	};
}

int main(void)
{
	//--------------------------------------------------------------------------------------
	// Initialization (code exécuté une fois au début du programme)
	//--------------------------------------------------------------------------------------

	Vector2 screenPos = { 0,0 };
	Vector2 screenDim = { WIDTH, HEIGHT };
	Rectangle screen = { 0, 0, WIDTH, HEIGHT };

	InitWindow(WIDTH, HEIGHT, "Projet 1 DEFI - Martine - Yann");
	InitAudioDevice();      // Initialize audio device
	SetTargetFPS(60);       // Set our game to run at 60 frames-per-second

	long screenShakeDuration = 300;

	// Menu possible : J-> Jeu, P-> Pause, T-> Texture Switcher, C-> Commencer, S-> Settings
	char menu[] = "C"; 
	//Pack de texture possible : N-> Nourriture, V-> Voiture

	GameData game = createGame();


	//Ball
	Vector2 inputVelocity = (Vector2){ 1.f, 1.f };
	Color padColor = BLACK;
	Color padCircleColor = RED;

	// SFX

	

	int curseur[2] = { 0,0 };

	int selectedSlot = 0;
	int cursorSlot = 0;
	long lastInputTime = clock();
	selectedSlot = 0;
	//Paddle
	game.paddle.circleRadius = game.paddle.box.dimension.y;
	float padInputMovement = 0;
	//game.paddle.texture = game.assetsRepository.textures[5];
	bool isScreenFading = false;
	float screenFadingIncrement = 255;
	AssetsPack voiturePack = {
		.padTexture = &game.assetsRepository.textures[5],
		.ballTexture = &game.assetsRepository.textures[7],
		.reboundSound = &game.assetsRepository.sounds[0]
	};

	
	ChangeAssetsPack(&game, &voiturePack);
	Rectangle returnArrowRect = { .x = WIDTH / 32, .y = HEIGHT / 42,.width = WIDTH / 16, .height = HEIGHT / 64 };
	Triangle returnArrowTriangle = { (Vector2) { WIDTH / 32, HEIGHT / 16 }, (Vector2) { WIDTH / 32, 0 }, (Vector2) { WIDTH / 64, HEIGHT / 32 } };
	int isHitboxShown = 1;
	RenderTexture2D target = LoadRenderTexture(screen.width, screen.height);
	Shader shader = LoadShader(0, "assets/shaders/bloom.fs");
	Button buttonSettings = CreateButtonWithTexture(WIDTH * (15.0 / 16.0), 0, WIDTH / 16.0, WIDTH / 16.0, &game.assetsRepository.textures[8]);
	Button buttonStart = CreateButtonWithText(WIDTH / 3.f, HEIGHT / 1.3f, WIDTH / 3.f, HEIGHT / 10.f, LIME, (ButtonText) { screen.width / 10.5, screen.height / 32, 30, WHITE, "Start" });
	Button buttonSettingHitboxShow = CreateButtonSettings(1, "Hitbox", &isHitboxShown);
	Button buttonSettingDriftOn = CreateButtonSettings(2, "Drift", &game.paddle.isDriftOn);
	Button buttonSettingBottomWallOn = CreateButtonSettings(3, "Bottom wall", &game.inputData.bottomWall);
	//addBall(&game.ballContainer, createBall((Vector2) { 160, 700 }, &voiturePack));

	#define NUMBER_OF_BUTTON_SETTINGS 3
	Button* buttonSettingArray[NUMBER_OF_BUTTON_SETTINGS] = { &buttonSettingHitboxShow ,&buttonSettingDriftOn ,&buttonSettingBottomWallOn };
	//--------------------------------------------------------------------------------------
	// Game loop principale (code exécuté à chaque frame (60 fois par secondes))
	//--------------------------------------------------------------------------------------
	while (!WindowShouldClose())    // Detect window close button or ESC key

	{
		for (int i = 0; i < game.ballContainer.size; i++)
		{
			game.ballContainer.balls[i].speed = 200;

		}
		
		SetMouseCursor(MOUSE_CURSOR_DEFAULT);

		if (IsKeyPressed('P')) {
			if (strcmp(menu, "J") == 0) {
				menu[0] = 'P';
				PlaySound(game.assetsRepository.sounds[3]);			
			}
			else {
				menu[0] = 'J';
				PlaySound(game.assetsRepository.sounds[2]);
			}
		}
		if (strcmp(menu, "C") == 0) {
			ChangeMenuWithButton(buttonSettings.rect, &menu, 'S');
			if (CheckCollisionPointRec(GetMousePosition(), buttonStart.rect)) {
				if (IsMouseButtonDown(0)) {
					menu[0] = 'J';
					isScreenFading = true;
					for (int i = 0; i < game.ballContainer.size; i++) {
						game.ballContainer.balls[i].pos = (Vector2){150+i*10, 700};
					}
					game.brickContainer = createLevel1();
					game.lastMenu = 'C';
				}
			}
		}
		if (strcmp(menu, "P") == 0)	{
			long shouldInput = clock() - lastInputTime > 150;
			if (shouldInput) {
				if (IsKeyDown(KEY_RIGHT) && shouldInput) {
					cursorSlot = ++cursorSlot % (27);
					lastInputTime = clock();
				}
				if (IsKeyDown(KEY_LEFT)) {
					cursorSlot = (cursorSlot +26 ) % (27); //-1
					lastInputTime = clock();
				}
				if (IsKeyDown(KEY_DOWN)) {
					cursorSlot = (cursorSlot + 3) % (27);
					lastInputTime = clock();
				}
				if (IsKeyDown(KEY_UP)) {
					cursorSlot = (cursorSlot + 24) % (27); //<=> -3
					lastInputTime = clock();
				}
			}
			if (cursorSlot == 0 && IsKeyPressed(KEY_ENTER)) {
				game.paddle.texture = &game.assetsRepository.textures[0];
			}
			if (cursorSlot == 1 && IsKeyPressed(KEY_ENTER)) {
				game.paddle.texture = &game.assetsRepository.textures[1];
			}
		
		}
		if (strcmp(menu,"J")==0) {
			ChangeMenuWithButton(buttonSettings.rect, &menu, 'S');
			for (int i = 0; i < game.ballContainer.size; i++) {
				game.ballContainer.balls[i].rotation += 2;
				if (IsKeyDown(KEY_S)) {
					game.ballContainer.balls[i].speed *= 5;
				}
			}

			//PAD MOVEMENT BY PLAYER
			int drift = 0;
			updateInputDataWithKeyBoard(&game.inputData, &drift);
			if ((drift == 1) && game.paddle.velocity > 0.2 && clock() - game.paddle.lastDrift > 350){
				if (IsSoundPlaying(game.assetsRepository.sounds[1])) {
					PauseSound(game.assetsRepository.sounds[1]);
				}
				PlaySound(game.assetsRepository.sounds[1]);
				game.paddle.lastDrift = clock();
				if (IsSoundPlaying(game.assetsRepository.sounds[1]) && fabs(padInputMovement) != 1.0) {
					SetSoundVolume(game.assetsRepository.sounds[1], fabs(padInputMovement));
				}
			}
			updateGame(&game);
		}

		BeginDrawing();
		{
			ClearBackground(BLACK);
			if (strcmp(menu, "S") == 0){
				ClearBackground(WHITE);
				ChangeMenuWithButton(buttonSettings.rect, &menu, 'S');

				manageArrow(&returnArrowTriangle, &returnArrowRect, &menu, &game.lastMenu);
			for (int i = 0; i < NUMBER_OF_BUTTON_SETTINGS-1; i++)
			{
				ChangeSettingsWithButton(buttonSettingArray[i]);
				drawButton(buttonSettingArray[i]);

			}
				ChangeSettingsWithButton(&buttonSettingHitboxShow);
				drawButton(&buttonSettingHitboxShow);

				ChangeSettingsWithButton(&buttonSettingDriftOn);
				drawButton(&buttonSettingDriftOn);

				ChangeSettingsWithButton(&buttonSettingBottomWallOn);
				drawButton(&buttonSettingBottomWallOn);
				
			}
			if (strcmp(menu, "J") == 0 || strcmp(menu, "P") == 0) {
				for (int i = 0; i < game.ballContainer.size; i++)
				{
					float timeSinceLastBounce = clock() - game.ballContainer.balls[i].lastBounce + 1;
				}
				manageArrow(&returnArrowTriangle, &returnArrowRect,&menu,&game.lastMenu);

				drawGame(&game);
				

				BeginShaderMode(shader);
				{
					DrawTextureRec(target.texture, (Rectangle) { 0, 0, (float)target.texture.width, (float)-target.texture.height }, (Vector2) { 0, 0 }, WHITE);
				}
				EndShaderMode();
				
				DrawText(TextFormat("Brick count: %lu", game.brickContainer.size), 10, 50, 10, WHITE);
				DrawText(TextFormat("Level: %lu", game.level), 10, 60, 10, WHITE);
				DrawText(TextFormat("Score: %lu", game.score), 10, 70, 10, WHITE);
				DrawText(TextFormat("soft : %s", "Martine"), 50, HEIGHT - 70, 10, WHITE);
				DrawText(TextFormat("hard: %s", "Yann"), 50, HEIGHT - 50, 10, WHITE);
				
				if (*(buttonSettingHitboxShow.parameter)) {
					for (int i = 0; i < game.ballContainer.size; i++) {
						DrawLineV(game.ballContainer.balls[i].pos, Vector2Add(game.ballContainer.balls[i].pos, Vector2Scale(game.ballContainer.balls[i].velocity, game.ballContainer.balls[i].speed)), GREEN);
						DrawCircleLinesV(game.ballContainer.balls[i].pos, game.ballContainer.balls[i].radius, GREEN);
					}
				}
				DrawRectangleRec(buttonSettings.rect, WHITE);
				drawButtonRotating(&buttonSettings);
				if (strcmp(menu, "P") == 0){
					DrawRectangleRec(screen, (Color) { 130, 130, 130, 155 });
					DrawTextureEx(game.assetsRepository.textures[2], Vector2Scale(screenDim, 0.2), 0, 1, WHITE);
					DrawTextureEx(game.assetsRepository.textures[0], getPos(0, 0), 0, 1, WHITE);
					DrawTextureEx(game.assetsRepository.textures[1], getPos(1, 0), 0, 1, WHITE);
					for (int i = 0; i < 3; i++){
						for (int j = 0; j < 9; j++) {
							if (cursorSlot == i+ j * 3){
								DrawRectangleRec(getRect(i, j), (Color) { 255, 255, 255, 125 });
							}
						}
					}
				}
			}
			else if (strcmp(menu, "C") == 0) {
				ClearBackground(WHITE);
				drawButton(&buttonStart);
				drawButtonRotating(&buttonSettings);
			}
			if (isScreenFading && screenFadingIncrement > 0){
				screenFadingIncrement -= 3;
				DrawRectangleRec(screen, (Color) { 255, 255, 255, screenFadingIncrement });
				if (screenFadingIncrement < 3) {
					isScreenFading = false;
				}

			}

		}
		EndDrawing();
	}
	UnloadAllAssets(&game.assetsRepository);
	CloseAudioDevice();
	CloseWindow();
	return 0;
}
