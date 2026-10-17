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

//----------------------------------------------------------------------------------
// Fonction main
//----------------------------------------------------------------------------------
Rectangle getRect(int i, int j) {
	return (Rectangle){ 
		600 * 0.231 + i * 600 * 2.15 / 12 , 
			800 * 0.223 + j * 800 * 1.05 / 17, 
			600 * 2 / 12,
			800 * 1.025 / 17 };
}

Vector2 getPos(int i, int j) {
	return (Vector2) {
		600 * 0.231 + i * 600 * 2.15 / 12,
			800 * 0.223 + j * 800 * 1.05 / 17
	};
}

int main(void)
{
	//--------------------------------------------------------------------------------------
	// Initialization (code exécuté une fois au début du programme)
	//--------------------------------------------------------------------------------------
	const int WIDTH = 600;
	const int HEIGHT = 800;

	Vector2 screenPos = { 0,0 };
	Vector2 screenDim = { WIDTH, HEIGHT };
	Rectangle screen = { 0, 0, WIDTH, HEIGHT };

	InitWindow(WIDTH, HEIGHT, "Projet 1 DEFI - Martine - Yann");
	InitAudioDevice();      // Initialize audio device
	SetTargetFPS(60);       // Set our game to run at 60 frames-per-second
	SetWindowIcon(LoadImage("assets/images/title.png"));

	// Menu possible : J-> Jeu, P-> Pause, T-> Texture Switcher, S-> Start
	char menu[] = "S"; 
	//Pack de texture possible : N-> Nourriture, V-> Voiture

	GameData game = createGame();


	//Ball
	Vector2 startPos = { 300, 650 };
	game.ball.velocity = Vector2Normalize((Vector2) { -0.8f, -0.2f });

	Vector2 inputVelocity = (Vector2){ 1.f, 1.f };
	
	Color padColor = BLACK;
	Color padCircleColor = RED;

	// SFX

	/*Sound soundArray[NUMBER_OF_SOUNDS];
	LoadSounds(soundArray, soundFilename);
	Image imageArray[NUMBER_OF_IMAGES];
	LoadImages(imageArray, imageFilename);

	//Modifying Image (to change)
	ImageResize(&imageArray[1], game.paddle.box.dimension.x, game.paddle.box.dimension.y);
	ImageResize(&imageArray[5], game.paddle.box.dimension.x, game.paddle.box.dimension.y);
	ImageRotate(&imageArray[2], 90);
	ImageResize(&imageArray[2], screen.width * 0.6, screen.height * 0.6);
	ResizeForBall(&imageArray[3], game.ball.radius);
	ResizeForBall(&imageArray[4], game.ball.radius);
	

	Texture2D textureArray[NUMBER_OF_IMAGES];
	LoadTextures(textureArray, imageArray);
	UnloadImages(imageArray);

	game.ball.texture = textureArray[4];*/
	int rotation = 0;
	int curseur[2] = { 0,0 };

	int selectedSlot = 0;
	int cursorSlot = 0;
	long lastInputTime = clock();
	Rectangle buttonStartRect = { WIDTH / 3.f, HEIGHT / 1.3f, WIDTH / 3.f, HEIGHT / 10.f };

	selectedSlot = 0;
	//Paddle
	game.paddle.circleRadius = game.paddle.box.dimension.y;
	float padInputMovement = 0;
	//game.paddle.texture = textureArray[5];
	bool isScreenFading = false;
	float screenFadingIncrement = 255;
	/*AssetsPack voiturePack = {
		.padTexture = textureArray[2],
		.ballTexture = textureArray[4],
		.reboundSound = soundArray[0]
	};*/

	RenderTexture2D target = LoadRenderTexture(screen.width, screen.height);
	Shader shader = LoadShader(0, "assets/shaders/bloom.fs");

	//--------------------------------------------------------------------------------------
	// Game loop principale (code exécuté à chaque frame (60 fois par secondes))
	//--------------------------------------------------------------------------------------
	while (!WindowShouldClose())    // Detect window close button or ESC key
	{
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
		if (strcmp(menu, "S") == 0) {
			


		}
		if (strcmp(menu, "P") == 0)
		{
			long shouldInput = clock() - lastInputTime > 150;
			if (shouldInput) {
				if (IsKeyDown(KEY_RIGHT) && shouldInput) {
					cursorSlot = ++cursorSlot % (9 * 3);
					lastInputTime = clock();
				}
				if (IsKeyDown(KEY_LEFT)) {
					cursorSlot = (cursorSlot - 1 + 9 * 3) % (9 * 3);
					lastInputTime = clock();
				}
				if (IsKeyDown(KEY_DOWN)) {
					cursorSlot = (cursorSlot + 3) % (9 * 3);
					lastInputTime = clock();
				}
				if (IsKeyDown(KEY_UP)) {
					cursorSlot = (cursorSlot - 3 + 9 * 3) % (9 * 3);
					lastInputTime = clock();
				}
			}
			if (cursorSlot == 0 && IsKeyPressed(KEY_ENTER)) {
				game.paddle.texture = game.assetsRepository.textures[0];
			}
			if (cursorSlot == 1 && IsKeyPressed(KEY_ENTER)) {
				game.paddle.texture = game.assetsRepository.textures[1];
			}
		
		}
		if (strcmp(menu,"J")==0)
		{
			if (IsKeyDown(KEY_S)) {
				game.ball.speed = 500;
			}
			else {
				game.ball.speed = 100;
			}
			/**/
			rotation++;
			//PAD MOVEMENT BY PLAYER
			bool left = IsKeyDown(KEY_LEFT);
			bool right = IsKeyDown(KEY_RIGHT);
			int drift = 0;
			if (left && !right) {
				padInputMovement = -1;
			}
			else if (right && !left) {
				padInputMovement = 1;
			}
			else {
				padInputMovement = 0;
				drift = 1;
			}
			if ((drift == 1) && game.paddle.velocity > 0.2 && clock() - game.ball.lastDrift > 350)
			{
				if (IsSoundPlaying(game.assetsRepository.sounds[1]))
				{
					PauseSound(game.assetsRepository.sounds[1]);
				}
				PlaySound(game.assetsRepository.sounds[1]);
				game.ball.lastDrift = clock();
			}
			if (IsSoundPlaying(game.assetsRepository.sounds[1]) && fabs(padInputMovement) != 1.0)
			{
				SetSoundVolume(game.assetsRepository.sounds[1], fabs(padInputMovement));
			}
			updateGame(&game, padInputMovement);
		}

		BeginDrawing();
		{
			ClearBackground(BLACK);
			drawGame(&game, rotation);

			if (strcmp(menu, "J") == 0 || strcmp(menu, "P") == 0) {
				DrawLineV(game.ball.pos, Vector2Add(game.ball.pos, Vector2Scale(game.ball.velocity, game.ball.speed)), GREEN);
				DrawCircleLinesV(game.ball.pos, game.ball.radius, GREEN);


				//BeginShaderMode(shader);
					DrawTextureRec(target.texture, (Rectangle) { 0, 0, (float)target.texture.width, (float)-target.texture.height }, (Vector2) { 0, 0 }, WHITE);
				//EndShaderMode();

				DrawFPS(10, 10);
				DrawText(TextFormat("Brick count: %lu", game.brickContainer.size), 10, 30, 10, WHITE);
				DrawText(TextFormat("Level: %lu", game.level), 10, 40, 10, WHITE);
				DrawText(TextFormat("soft : %s", "Martine"), 50, HEIGHT - 70, 10, BLACK);
				DrawText(TextFormat("hard: %s", "Yann"), 50, HEIGHT - 50, 10, BLACK);

				DrawTextureEx(game.assetsRepository.textures[3], Vector2Rotate(screenDim, 0.2), 0, 0.6, WHITE);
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
			else if (strcmp(menu, "S") == 0) {
					ClearBackground(WHITE);
					if (CheckCollisionPointRec(GetMousePosition(), buttonStartRect)){
						DrawRectangleRec(buttonStartRect, LIME);
						if (IsMouseButtonDown(0))
						{
							isScreenFading = true;
							menu[0] = 'J';
							game.brickContainer = createLevel1();
						}
					}
					else {
						DrawRectangleRec(buttonStartRect, GREEN);
					}
					DrawText("Start", buttonStartRect.x + WIDTH / 10.5, buttonStartRect.y + HEIGHT / 32, 30, WHITE);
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
//	UnloadTextures(textureArray);
	//UnloadSounds(soundArray);
	UnloadAllAssets(&game.assetsRepository);
	CloseAudioDevice();
	CloseWindow();
	return 0;
}
