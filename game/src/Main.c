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
	
	//Ball
	float ballX = 150.;
	float ballY = 300.;
	Vector2 velocity = (Vector2){ 1., 1. };
	float ballRadius = 10.0;
	Color ballColor = ORANGE;
	float ballSpeed = 325;
	float ballFriction = 0.9;
	float ballLeftBound = ballRadius;
	float ballRightBound = WIDTH - ballRadius;

	//Paddle
	float padX = 150.;
	float padY = 750.;
	float padWidth = 100.;
	float padHeight = 30.;
	float padCircleRadius = padHeight / 2;
	float padSpeed = 400;
	Color padColor = BLACK;
	Color padCircleColor= RED;
	float padFriction = 0.95;
	float padInputMovement = 0;
	float padRightBound = WIDTH - (padWidth + padCircleRadius);
	float padLeftBound = padCircleRadius;



	//Brick
	float brickX = 100;
	float brickY = 200;
	float brickWidth = 100;
	float brickHeight= 50;


	//--------------------------------------------------------------------------------------
	// Game loop principale (code exécuté à chaque frame (60 fois par secondes))
	//--------------------------------------------------------------------------------------
	while (!WindowShouldClose())    // Detect window close button or ESC key
	{
		//PAD MOVEMENT BY PLAYER
		bool left = IsKeyDown(KEY_LEFT);
		bool right = IsKeyDown(KEY_RIGHT);

		if (left && !right) {
			padInputMovement = -1;
		}
		else if (right && !left) {
			padInputMovement = 1;
		}
		else padInputMovement*= padFriction;

		//COLLISION CHECK FOR PAD
		float newPadX = padX + padInputMovement * padSpeed * GetFrameTime();

		if (padRightBound < newPadX) {
			padX = padRightBound;
		}
		else if (newPadX < padLeftBound) {
			padX = padLeftBound;
		}
		else padX = newPadX;


		// BALL MOVEMENT BY PLAYER
		/*
		Vector2 inputVelocity = (Vector2){ 0, 0 };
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
		}

		if (Vector2Length(inputVelocity) == 0) {
			
		}
		*/
		velocity = Vector2Scale(Vector2Normalize(velocity), ballSpeed*GetFrameTime());
		
		

		//COLLISION CHECK FOR BALL
		float newBallX = ballX+ velocity.x;
		if (newBallX < ballLeftBound)
		{
			ballX = ballLeftBound;
			velocity.x = -velocity.x;
		}
		else if(newBallX > ballRightBound)
		{
			ballX = ballRightBound;
			velocity.x = -velocity.x;

		}else ballX += velocity.x;
		
		float newBallY = ballY + velocity.y;

		if (newBallY - ballRadius < 0)
		{
			ballY = ballRadius;
			velocity.y = -velocity.y;
		}
		else if (newBallY + ballRadius > HEIGHT)
		{
			ballY = HEIGHT - ballRadius;
			velocity.y = -velocity.y;

		}
		else { 
			ballY += velocity.y; 
		}


		BeginDrawing();
		{
			ClearBackground(RAYWHITE);
			
			//Ball
			DrawCircle(ballX, ballY, ballRadius, ballColor);

			//Paddle
			DrawCircle(padX, padY + padCircleRadius, padCircleRadius, padCircleColor);
			DrawCircle(padX + padWidth, padY + padCircleRadius, padCircleRadius, padCircleColor);
			DrawRectangle(padX, padY, padWidth, padHeight, padColor);

			//Bricks
			DrawRectangle(100, 200, 100, 50, BLUE);
					

			DrawFPS(10, 10);
			DrawText(TextFormat("ballY: %f", ballY), 10, 30, 10, BLACK);

			DrawText(TextFormat("soft : %s", "Martine"), 50, HEIGHT - 70, 10, BLACK);
			DrawText(TextFormat("hard: %s", "Yann"), 50, HEIGHT - 50, 10, BLACK);
		}
		EndDrawing();
	}

	CloseAudioDevice();
	CloseWindow();      

	return 0;
}
