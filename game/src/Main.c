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

#include "BrickbreakerData.h"
#include "DrawingFunctions.h"
#include "GameLogic.h"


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

	InitWindow(WIDTH, HEIGHT, "Projet 1 DEFI - Martine - Yann");
	InitAudioDevice();      // Initialize audio device
	SetTargetFPS(60);       // Set our game to run at 60 frames-per-second

	Vector2 screenShake = (Vector2){ 0., 0. };
	long screenShakeDuration = 300;
	
	//Ball
	Vector2 ballPos = {300.,150.};
	Vector2 velocity = (Vector2){ 1., 1. };
	float ballRadius = 20.0;
	Color ballColor = ORANGE;
	float ballSpeed = 500;
	float ballFriction = 0.9;
	float ballLeftBound = ballRadius;
	float ballRightBound = WIDTH - ballRadius;
	long lastBounce = clock() - 1000000;
	long lastDrift = clock() - 1000000;

	Vector2 inputVelocity = (Vector2){ 1., 1. };
	//Paddle
	Vector2 padPos = { 150,750 };
	Vector2 padDim = { 100,30 };
	float padCircleRadius = padDim.y;
	float padSpeed = 400;
	float padFriction = 0.925;
	float padInputMovement = 0;
	float padRightBound = WIDTH - (padDim.x + padCircleRadius);
	float padLeftBound = padCircleRadius;
	Color padColor = BLACK;
	Color padCircleColor = RED;


	//Brick
	float brickX = 100;
	float brickY = 200;
	float brickWidth = 100;
	float brickHeight= 50;

	// SFX
	Sound rebound_mp3 = LoadSound("assets/sounds/boom.mp3");
	Sound drift_mp3 = LoadSound("assets/sounds/drift.mp3");
	Image amiImage = LoadImage("assets/images/LACOURSE2.png");
	Image saucissonImage = LoadImage("assets/images/saucisson.png");
	Texture2D ami = LoadTextureFromImage(amiImage);
	Texture2D saucisson = LoadTextureFromImage(saucissonImage);
	UnloadImage(amiImage);
	UnloadImage(saucissonImage);
	//--------------------------------------------------------------------------------------
	// Game loop principale (code exécuté à chaque frame (60 fois par secondes))
	//--------------------------------------------------------------------------------------
	while (!WindowShouldClose())    // Detect window close button or ESC key
	{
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
			padInputMovement *= padFriction;
			drift = 1;
		}
		//COLLISION CHECK FOR PAD
		float newPadX = padPos.x + padInputMovement * padSpeed * GetFrameTime();
		
		if ((drift == 1) && ( (int) newPadX != (int) padPos.x) && clock()-lastDrift>350)
		{
			if (IsSoundPlaying(drift_mp3))
			{
				PauseSound(drift_mp3);
			}
			PlaySound(drift_mp3);
			lastDrift = clock();
		}
		if (IsSoundPlaying(drift_mp3) && fabs(padInputMovement) != 1.0)
		{
			SetSoundVolume(drift_mp3, fabs(padInputMovement));
		}


		if (padRightBound < newPadX) {
			padPos.x = padRightBound;
		}
		else if (newPadX < padLeftBound) {
			padPos.x = padLeftBound;
		}
		else padPos.x = newPadX;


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
		

		velocity = Vector2Scale(Vector2Normalize(inputVelocity), ballSpeed*GetFrameTime());
		Rectangle padRectangle = { padPos.x,padPos.y,padDim.x,padDim.y };
		Vector2 padRightCircle = (Vector2){ padPos.x, padPos.y + padCircleRadius };
		Vector2 padLeftCircle = (Vector2){ padPos.x + padDim.x, padPos.y + padCircleRadius };

		//COLLISION CHECK FOR BALL
		float newBallX = ballPos.x+ velocity.x;
		if (newBallX < ballLeftBound)
		{
			ballPos.x = ballLeftBound;
			inputVelocity.x = -inputVelocity.x;
		}
		else if(newBallX > ballRightBound)
		{
			ballPos.x = ballRightBound;
			inputVelocity.x = -inputVelocity.x;

		}else ballPos.x += velocity.x;
		
		float newBallY = ballPos.y + velocity.y;

		if (newBallY - ballRadius < 0)
		{
			ballPos.y = ballRadius;
			inputVelocity.y = -inputVelocity.y;
		}
		else if (newBallY + ballRadius > HEIGHT)
		{
			ballPos.y = HEIGHT - ballRadius;
			inputVelocity.y = -inputVelocity.y;
		}
		else {
			if (CheckCollisionCircleRec((Vector2) { ballPos.x, ballPos.y }, ballRadius, padRectangle)) {
				ballPos.y = padPos.y-ballRadius;
				inputVelocity.y = -abs(inputVelocity.y);
				lastBounce = clock();
				PlaySound(rebound_mp3);
			}
			else if (CheckCollisionCircles(padLeftCircle, padCircleRadius, (Vector2) { ballPos.x, ballPos.y }, ballRadius))
			{
				//ballRadius += 50;
				float ballLeftBound = ballRadius;
				float ballRightBound = WIDTH - ballRadius;
				lastBounce = clock();
				PlaySound(rebound_mp3);
			}
			else if (CheckCollisionCircles(padRightCircle, padCircleRadius, (Vector2) { ballPos.x, ballPos.y }, ballRadius))
			{
				//ballRadius += 50;
				float ballLeftBound = ballRadius;
				float ballRightBound = WIDTH - ballRadius; 
				lastBounce = clock();
				PlaySound(rebound_mp3);
			}

			ballPos.y += velocity.y; 
		}

			


		BeginDrawing();
		{

			screenShake.x = max((rand() / (double) 0x7fff) * ((lastBounce - clock() + screenShakeDuration) / (double)screenShakeDuration), 0) * 20;
			screenShake.y = max((rand() / (double) 0x7fff) * ((lastBounce - clock() + screenShakeDuration) / (double) screenShakeDuration), 0) * 20;
			ClearBackground(RAYWHITE);
			
			//Ball
			//DrawCircle(ballPos.x + screenShake.x, ballPos.y + screenShake.y, max(ballRadius, (lastBounce - clock() + 150) * 0.3), ballColor);
			float timeSinceLastBounce = clock() - lastBounce + 1;
			float actualRadius = ballRadius; // en pixels
			//actualRadius = (sin(clock() / 1000)) * Clamp((150 - timeSinceLastBounce)/ 150, 0, 1) * 10 + actualRadius;
			DrawTextureEx(saucisson, Vector2Add((Vector2) { -actualRadius, -actualRadius }, Vector2Add(ballPos, screenShake)), 0, actualRadius * 0.002, WHITE);

			/*Paddle*/
			DrawCircle(padPos.x + screenShake.x, padPos.y + padCircleRadius + screenShake.y, padCircleRadius, padCircleColor);
			DrawCircle(padPos.x + padDim.x + screenShake.x, padPos.y + padCircleRadius + screenShake.y, padCircleRadius, padCircleColor);
			DrawRectangle(padPos.x + screenShake.x, padPos.y + screenShake.y, padDim.x, padDim.y, padColor);
			DrawTextureEx(ami, (Vector2) { padPos.x + screenShake.x - padCircleRadius*2, padPos.y + screenShake.y}, 0, 2,WHITE);


			//Bricks
			DrawRectangle(100 + screenShake.x, 200 + screenShake.y, 100, 50, BLUE);
					

			DrawFPS(10, 10);
			DrawText(TextFormat("ballPos.y: %f", ballPos.y), 10, 30, 10, BLACK);

			DrawText(TextFormat("soft : %s", "Martine"), 50, HEIGHT - 70, 10, BLACK);
			DrawText(TextFormat("hard: %s", "Yann"), 50, HEIGHT - 50, 10, BLACK);
		}
		EndDrawing();
	}

	CloseAudioDevice();
	CloseWindow();
	UnloadTexture(ami);
	return 0;
}
