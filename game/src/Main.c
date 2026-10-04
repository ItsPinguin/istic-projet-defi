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

//----------------------------------------------------------------------------------
// Fonction main
//----------------------------------------------------------------------------------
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
	Vector2 screenShake = (Vector2){ 0., 0. };
	long screenShakeDuration = 300;



	// Menu possible : J-> Jeu, P-> Pause, T-> Texture Switcher, S-> Start
	char menu[] = "S"; 
	//Pack de texture possible : N-> Nourriture, V-> Voiture

	GameData game = createGame();


	//Ball
	Vector2 startPos = { 300, 650 };
	game.ball.velocity = Vector2Normalize((Vector2) { -0.8, -0.2 });

	Vector2 inputVelocity = (Vector2){ 1., 1. };
	
	Color padColor = BLACK;
	Color padCircleColor = RED;

	// SFX
	Sound rebound_mp3 = LoadSound("assets/sounds/boom.mp3");
	Sound drift_mp3 = LoadSound("assets/sounds/drift.mp3");
	Sound closing = LoadSound("assets/sounds/closing.mp3");
	Sound opening = LoadSound("assets/sounds/opening.mp3");
	Image amiImage = LoadImage("assets/images/LACOURSE2.png");
	Image kebabImage = LoadImage("assets/images/kebab.png");
	Image* kebabImagePtr = &kebabImage;
	ImageResize(kebabImagePtr, game.paddle.box.dimension.x, game.paddle.box.dimension.y);

	Image inventoryImage = LoadImage("assets/images/inventory.png");
	Image *inventoryImagePtr = &inventoryImage;
	ImageRotate(inventoryImagePtr, 90);
	ImageResize(inventoryImagePtr, screen.width*0.6, screen.height * 0.6);

	Texture2D kebab = LoadTextureFromImage(kebabImage);
	Texture2D ami = LoadTextureFromImage(amiImage);
	Texture2D inventory = LoadTextureFromImage(inventoryImage);
	Image saucissonImage = LoadImage("assets/images/saucisson.png");
	Image* saucissonImagePtr = &saucissonImage;
	ImageResize(saucissonImagePtr, saucissonImage.width * game.ball.radius * 0.004, saucissonImage.height * game.ball.radius * 0.004);
	Texture2D saucisson = LoadTextureFromImage(saucissonImage);
	UnloadImage(kebabImage);
	UnloadImage(amiImage);

	game.ball.texture = saucisson;
	UnloadImage(saucissonImage);
	UnloadImage(inventoryImage);
	int rotation = 0;
	int curseur[2] = { 0,0 };

	butt allButton[3][9];
	Rectangle buttonStartRect = { WIDTH / 3, HEIGHT / 1.3, WIDTH / 3, HEIGHT / 10 };
	//butt buttonStart = {}

	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 9; j++)
		{
			allButton[i][j] = (butt){screen.width * 0.231 + i * screen.width * 2.15 / 12 , screen.height * 0.223 + j * screen.height * 1.05 / 17, screen.width * 2 / 12,screen.height * 1.025 / 17,true,false};
		}	}

	allButton[curseur[0]][curseur[1]].isSelected = true;
	//Paddle
	game.paddle.circleRadius = game.paddle.box.dimension.y;
	float padInputMovement = 0;
	game.paddle.texture = kebab;
	bool isScreenFading = false;
	float screenFadingIncrement = 255;
	//--------------------------------------------------------------------------------------
	// Game loop principale (code exécuté à chaque frame (60 fois par secondes))
	//--------------------------------------------------------------------------------------
	while (!WindowShouldClose())    // Detect window close button or ESC key
	{
		if (IsKeyPressed('P')) {
			if (strcmp(menu, "J") == 0) {
				menu[0] = 'P';
				PlaySound(opening);
			}
			else {
				menu[0] = 'J';
				PlaySound(closing);
			}
		}
		if (strcmp(menu, "S") == 0) {
			


		}
		if (strcmp(menu, "P") == 0)
		{
			if (IsKeyPressed('V')) {
				if (curseur[0] >= 2) {
					if (curseur[1] >= 8)
					{
						allButton[curseur[0]][curseur[1]].isSelected = false;

						curseur[0] = 0;
						curseur[1] = 0;
						allButton[curseur[0]][curseur[1]].isSelected = true;
					}
					else {
						allButton[curseur[0]][curseur[1]].isSelected = false;
						curseur[0] = 0;
						curseur[1]++;
						allButton[curseur[0]][curseur[1]].isSelected = true;

					}
				}
				else {
					allButton[curseur[0]][curseur[1]].isSelected = false;

					curseur[0]++;
					allButton[curseur[0]][curseur[1]].isSelected = true;

				}
			}
			if (IsKeyPressed('C')) {
				if (curseur[0] <= 0) {
					if (curseur[1] <= 0)
					{

						allButton[curseur[0]][curseur[1]].isSelected = false;
						curseur[0] = 2;
						curseur[1] = 8;
						allButton[curseur[0]][curseur[1]].isSelected = true;
					}
					else {
						allButton[curseur[0]][curseur[1]].isSelected = false;

						curseur[0] = 2;
						curseur[1]--;
						allButton[curseur[0]][curseur[1]].isSelected = true;
					}
				}
				else {
					allButton[curseur[0]][curseur[1]].isSelected = false;

					curseur[0]--;
					allButton[curseur[0]][curseur[1]].isSelected = true;
				}
			}
			


			if (curseur[0] == 0 && curseur[1] == 1 && IsKeyPressed('F')) {
				game.paddle.texture = ami;
			}
			if (curseur[0] == 1 && curseur[1] == 1 && IsKeyPressed('F')) {
				game.paddle.texture = kebab;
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
				if (IsSoundPlaying(drift_mp3))
				{
					PauseSound(drift_mp3);
				}
				PlaySound(drift_mp3);
				game.ball.lastDrift = clock();
			}
			if (IsSoundPlaying(drift_mp3) && fabs(padInputMovement) != 1.0)
			{
				SetSoundVolume(drift_mp3, fabs(padInputMovement));
			}

			updateGame(&game, padInputMovement);


		}
		BeginDrawing();
		{
			ClearBackground(BLACK);

			if (strcmp(menu, "J") == 0 || strcmp(menu, "P") == 0) {
				screenShake.x = max((rand() / (double)0x7fff) * ((game.ball.lastBounce - clock() + screenShakeDuration) / (double)screenShakeDuration), 0) * 20;
				screenShake.y = max((rand() / (double)0x7fff) * ((game.ball.lastBounce - clock() + screenShakeDuration) / (double)screenShakeDuration), 0) * 20;
				float timeSinceLastBounce = clock() - game.ball.lastBounce + 1;

				// drawBall(&game.ball, screenShake,rotation);

				DrawLineV(game.ball.pos, Vector2Add(game.ball.pos, Vector2Scale(game.ball.velocity, game.ball.speed)), GREEN);
				DrawCircleLinesV(game.ball.pos, game.ball.radius, GREEN);
				//Paddle
				// drawPaddle(&game.paddle, screenShake);
				//Bricks
				// drawBricks(&game.brickContainer, screenShake);

				drawGame(&game, rotation);
				DrawFPS(10, 10);
				DrawText(TextFormat("Brick count: %lu", game.brickContainer.size), 10, 30, 10, WHITE);
				DrawText(TextFormat("soft : %s", "Martine"), 50, HEIGHT - 70, 10, BLACK);
				DrawText(TextFormat("hard: %s", "Yann"), 50, HEIGHT - 50, 10, BLACK);

				DrawTextureEx(inventory, Vector2Rotate(screenDim, 0.2), 0, 0.6, WHITE);
				if (strcmp(menu, "P") == 0)
				{
					DrawRectangleRec(screen, (Color) { 130, 130, 130, 155 });
					DrawTextureEx(inventory, Vector2Scale(screenDim, 0.2), 0, 1, WHITE);
					DrawTextureEx(ami, (Vector2) { allButton[0][1].x, allButton[0][1].y }, 0, 1, WHITE);
					DrawTextureEx(kebab, (Vector2) { allButton[1][1].x, allButton[1][1].y }, 0, 1, WHITE);
					for (int i = 0; i < 3; i++)
					{
						for (int j = 0; j < 9; j++)

							if (allButton[i][j].isSelected) {			//(CheckCollisionPointRec(GetMousePosition(), (Rectangle) { allButton[i][j].x, allButton[i][j].y, allButton[i][j].width, allButton[i][j].height })) {
								DrawRectangleRec((Rectangle) { allButton[i][j].x, allButton[i][j].y, allButton[i][j].width, allButton[i][j].height }, (Color) { 255, 255, 255, 125 });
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
						}
					}
					else {
						DrawRectangleRec(buttonStartRect, GREEN);
					}
					DrawText("Start", buttonStartRect.x + WIDTH / 10.5, buttonStartRect.y + HEIGHT / 32, 30, WHITE);
			}
			if (isScreenFading && screenFadingIncrement > 0)
			{
				screenFadingIncrement -= 3;
				DrawRectangleRec(screen, (Color) { 255, 255, 255, screenFadingIncrement });
				if (screenFadingIncrement < 3) {
					isScreenFading = false;
				}if (screenFadingIncrement < 200) {
					for (int i = 0; i < game.brickContainer.size; i++)
					{
						game.brickContainer.bricks[i].spawnTime = clock();
						game.brickContainer.bricks[i].spawnSalt = (clock() + rand()) % 100;
					}
				}
			}
		}
		EndDrawing();
	}

	CloseAudioDevice();
	CloseWindow();
	UnloadTexture(kebab);
	UnloadTexture(ami);
	UnloadTexture(inventory);
	UnloadTexture(saucisson);
	return 0;
}
