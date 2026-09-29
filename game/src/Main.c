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
*     Nom prénom : McNamara Martine
*     Nom prénom : de Chauvigny de Blot Yann
*     Numéro binôme sur Moodle : 
*/

#include "raylib.h"
#include "raymath.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "ArduinoComP1DEFI.h"
#include "TextureManager.h"

#include "BrickbreakerData.h"
#include "DrawingFunctions.h"
#include "GeometryIntersection.h"
#include "GameLogic.h"
#include "Button.h"


//Source : Stack Overflow : https://stackoverflow.com/questions/22219933/how-to-change-the-value-of-char-pointer
static void ChangeTheWord(char* str, size_t maxlen, char newWord)
{
	strncpy(str, newWord, maxlen - 1);
	str[maxlen] = '\0';
}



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
	
	Vector2 screenShake = (Vector2){ 0., 0. };
	long screenShakeDuration = 300;
	// Menu possible : J-> Jeu, P-> Pause, T-> Texture Switcher
	char menu[] = "J"; 
	//Pack de texture possible : N-> Nourriture, V-> Voiture


	//Ball
	Vector2 startPos = { 300,600 };
	Ball ball = createBall(startPos);
	ball.velocity = (Vector2){ 0.2, 0.4 };

	Vector2 inputVelocity = (Vector2){ 1., 1. };
	//Paddle
	Vector2 padPos = { 150,750 };
	Vector2 padDim = { 100,30 };
	Paddle paddle = (Paddle){
		.box = (RectangleV) { padPos, padDim},
		.friction = 0.075,
		.velocity = 0,
		.speed = 400
	};
	float padCircleRadius = paddle.box.dimension.y;
	float padSpeed = 400;
	float padFriction = 0.925;
	float padInputMovement = 0;
	float padRightBound = WIDTH - (paddle.box.dimension.x + padCircleRadius);
	float padLeftBound = padCircleRadius;
	Color padColor = BLACK;
	Color padCircleColor = RED;


	//Brick
	Brick brick = (Brick){
		.rect = (RectangleV) { {100, 200}, {100, 50}},
		.color = BLUE
	};
	float brickX = 100;
	float brickY = 200;
	float brickWidth = 100;
	float brickHeight= 50;

	// SFX
	Sound rebound_mp3 = LoadSound("assets/sounds/boom.mp3");
	Sound drift_mp3 = LoadSound("assets/sounds/drift.mp3");
	Sound closing = LoadSound("assets/sounds/closing.mp3");
	Sound opening = LoadSound("assets/sounds/opening.mp3");
	Image amiImage = LoadImage("assets/images/LACOURSE2.png");
	Image saucissonImage = LoadImage("assets/images/saucisson.png");
	Image kebabImage = LoadImage("assets/images/kebab.png");
	Image* kebabImagePtr = &kebabImage;
	ImageResize(kebabImagePtr, padDim.x, padDim.y);

	Image inventoryImage = LoadImage("assets/images/inventory.png");
	Image *inventoryImagePtr = &inventoryImage;

	ImageRotate(inventoryImagePtr, 90);
	ImageResize(inventoryImagePtr, screen.width*0.6, screen.height * 0.6);
	Texture2D kebab = LoadTextureFromImage(kebabImage);
	Texture2D ami = LoadTextureFromImage(amiImage);
	Texture2D inventory = LoadTextureFromImage(inventoryImage);
	Texture2D saucisson = LoadTextureFromImage(saucissonImage);
	UnloadImage(kebabImage);
	UnloadImage(amiImage);

	UnloadImage(saucissonImage);
	UnloadImage(inventoryImage);
	int rotation = 0;
	Texture2D padTexture = kebab;
	int curseur[2] = { 0,0 };

	butt allButton[3][9];


	for (int i = 0; i < 3; i++)
	{
		for (int j = 0; j < 9; j++)
		{
			allButton[i][j] = (butt){screen.width * 0.231 + i * screen.width * 2.15 / 12 , screen.height * 0.223 + j * screen.height * 1.05 / 17, screen.width * 2 / 12,screen.height * 1.025 / 17,true,false};
		}
	}
	allButton[curseur[0]][curseur[1]].isSelected = true;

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
				padTexture = ami;
			}
			if (curseur[0] == 1 && curseur[1] == 1 && IsKeyPressed('F')) {
				padTexture = kebab;
			}
		}
		if (strcmp(menu,"J")==0)
		{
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
				padInputMovement *=padFriction ;
				drift = 1;
			}
			paddle = movePaddle(paddle, padInputMovement);
			//COLLISION CHECK FOR PAD
			//float newPadX = paddle.box.topLeft.x + padInputMovement * padSpeed * GetFrameTime();

			if ((drift == 1) && paddle.velocity > 0.2 && clock() - ball.lastDrift > 350) 
			{
				if (IsSoundPlaying(drift_mp3))
				{
					PauseSound(drift_mp3);
				}
				PlaySound(drift_mp3);
				ball.lastDrift = clock();
			}
			if (IsSoundPlaying(drift_mp3) && fabs(padInputMovement) != 1.0)
			{
				SetSoundVolume(drift_mp3, fabs(padInputMovement));
			}


		

		// BALL MOVEMENT BY PLAYER
		/*
		if (IsKeyDown(KEY_W) && !IsKeyDown(KEY_S)) {
			inputVelocity.y = -1;
		}
		else if (IsKeyDown(KEY_S) && !IsKeyDown(KEY_W)) {
			inputVelocity.y = 1;
		}

		if (IsKeyDown(KEY_A) && !IsKeyDown(KEY_D)) {
			inputVelocity.x = -1;
		}
		else if (IsKeyDown(KEY_D) && !IsKeyDown(KEY_A)) {
			inputVelocity.x = 1;
		}*/

		float distanceAParcourir = ball.speed * GetFrameTime();
		IntersectionData inter = collide(ball, paddle, brick);
		
		if (inter.hasIntersection && inter.intersectionDistance <= distanceAParcourir)
		{
			//ball.pos = inter.intersectionPoint;
			ball.velocity = inter.reflectedDirection;
			ball.lastBounce = clock();
		}
		else {
			ball.pos = Vector2Add(ball.pos, Vector2Scale(ball.velocity, distanceAParcourir));
		}
		

		/*ball.velocity = Vector2Scale(Vector2Normalize(inputVelocity), ball.speed*GetFrameTime());
		Rectangle padRectangle = { padPos.x,padPos.y,padDim.x,padDim.y };
		Vector2 padRightCircle = (Vector2){ padPos.x, padPos.y + padCircleRadius };
		Vector2 padLeftCircle = (Vector2){ padPos.x + padDim.x, padPos.y + padCircleRadius };

			//COLLISION CHECK FOR BALL
			float newBallX = ball.pos.x + ball.velocity.x;
			if (newBallX < ball.leftBound)
			{
				ball.pos.x = ball.leftBound;
				inputVelocity.x = -inputVelocity.x;
			}
			else if (newBallX > ball.rightBound)
			{
				ball.pos.x = ball.rightBound;
				inputVelocity.x = -inputVelocity.x;

			}
			else ball.pos.x += ball.velocity.x;

			float newBallY = ball.pos.y + ball.velocity.y;

			if (newBallY - ball.radius < 0)
			{
				ball.pos.y = ball.radius;
				inputVelocity.y = -inputVelocity.y;
			}
			else if (newBallY + ball.radius > HEIGHT)
			{
				ball.pos.y = HEIGHT - ball.radius;
				inputVelocity.y = -inputVelocity.y;
			}
			else {
				if (CheckCollisionCircleRec(ball.pos, ball.radius, padRectangle)) {
					ball.pos.y = padPos.y - ball.radius;
					inputVelocity.y = -abs(inputVelocity.y);
					ball.lastBounce = clock();
					PlaySound(rebound_mp3);
				}
				else if (CheckCollisionCircles(padLeftCircle, padCircleRadius, ball.pos, ball.radius))
				{
					ball.leftBound = ball.radius;
					ball.rightBound = WIDTH - ball.radius;
					ball.lastBounce = clock();
					PlaySound(rebound_mp3);
				}
				else if (CheckCollisionCircles(padRightCircle, padCircleRadius, ball.pos, ball.radius))
				{
					ball.leftBound = ball.radius;
					ball.rightBound = WIDTH - ball.radius;
					ball.lastBounce = clock();
					PlaySound(rebound_mp3);
				}

			ball.pos.y += ball.velocity.y; 
		}*/

		}
		BeginDrawing();
		{

			screenShake.x = max((rand() / (double) 0x7fff) * ((ball.lastBounce - clock() + screenShakeDuration) / (double)screenShakeDuration), 0) * 20;
			screenShake.y = max((rand() / (double) 0x7fff) * ((ball.lastBounce - clock() + screenShakeDuration) / (double) screenShakeDuration), 0) * 20;
			ClearBackground(RAYWHITE);
			
			//Ball
			//DrawCircle(ballPos.x + screenShake.x, ballPos.y + screenShake.y, max(ballRadius, (lastBounce - clock() + 150) * 0.3), ballColor);
			float timeSinceLastBounce = clock() - ball.lastBounce + 1;
			float actualRadius = ball.radius; // en pixels
			//actualRadius = (sin(clock() / 1000)) * Clamp((150 - timeSinceLastBounce)/ 150, 0, 1) * 10 + actualRadius;
			DrawTextureEx(saucisson, Vector2Add((Vector2) { -actualRadius, -actualRadius }, Vector2Add(ball.pos, screenShake)), 0, actualRadius * 0.002, WHITE);

			/*Paddle (DO NOT REMOVE IT SIR*)/
			DrawCircle(paddle.box.topLeft.x + screenShake.x, paddle.box.topLeft.y + padCircleRadius + screenShake.y, padCircleRadius, padCircleColor);
			DrawCircle(paddle.box.topLeft.x + paddle.box.dimension.x + screenShake.x, paddle.box.topLeft.y + padCircleRadius + screenShake.y, padCircleRadius, padCircleColor);
			DrawRectangle(paddle.box.topLeft.x + screenShake.x, paddle.box.topLeft.y + screenShake.y, paddle.box.dimension.x, paddle.box.dimension.y, padColor);
			*/
			DrawTextureEx(padTexture, (Vector2) { paddle.box.topLeft.x + screenShake.x - padCircleRadius * 2, paddle.box.topLeft.y + screenShake.y }, 0, 2, WHITE);

			//Bricks
			DrawRectangle(brickX + screenShake.x, brickY + screenShake.y, brickWidth, brickHeight, BLUE);
					

			DrawFPS(10, 10);
			DrawText(TextFormat("ball.pos.y: %f",ball.pos.y), 10, 30, 10, BLACK);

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
						
						if (allButton[i][j].isSelected){			//(CheckCollisionPointRec(GetMousePosition(), (Rectangle) { allButton[i][j].x, allButton[i][j].y, allButton[i][j].width, allButton[i][j].height })) {
							DrawRectangleRec((Rectangle) { allButton[i][j].x, allButton[i][j].y, allButton[i][j].width, allButton[i][j].height }, (Color) {255,255,255,125});
						}
				}


				//DrawRectangleRec((Rectangle) { allButton[curseur[0]][curseur[1]].x, allButton[curseur[0]][curseur[1]].y, allButton[curseur[0]][curseur[1]].width, allButton[curseur[0]][curseur[1]].height }, (Color) { 255, 255, 255, 125 });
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
