#pragma once



//#include <raylib.h>
//#include <raymath.h>

#include "BrickbreakerData.h"
#include "Button.h"


// ----------------


void drawBall(Ball* ball,Vector2 screenShake);//, int rotation);
void drawPaddle(Paddle* paddle, Vector2 screenShake);//, int rotation);
void drawBrick(DrawingData* drawingData, Brick* b, Vector2 screenShake);//, int rotation);	
// ----------------

void drawBricks(DrawingData* drawingData, BrickContainer* bc, Vector2 screenShake);
void drawBalls(BallContainer* bc, Vector2 screenShake);

// ----------------

// Calcule la couleur associé au nombre de coup restant pour détruire la brique
Color targetBrickColor(Brick* brick);

// Rapproche une couleur d'une autre. 
// La couleur renvoyée correspond à un entre-deux entre current et target. 
// Plus fadeValue est proche de 1, plus le résultat est proche de target.
Color fadeToward(Color current, Color target, float fadeValue);

// Rapproche la couleur de chaque brique de la couleur correspondant à leur hitLeft
void fadeBricks(BrickContainer* bc, float fadeValue); 

// ----------------

// Dessine un rectangle contenant un texte.
// void drawRectangleWithText(const char* text, RectangleV rect, Color background); // A DECOMMENTER

// ----------------

void drawGame(GameData* game); // A DECOMMENTER
void drawRotatingTexture(Texture2D* texture, Vector2 pos, int rotation);
void drawButton(Button* button);
void drawButtonRotating(Button* button);
void DrawTexts(GameData* game);
void DrawTheJeu(GameData* game, Shader shader, RenderTexture2D target, Button* buttonSettingArray, Button* ButtonArray, int cursorSlot);
void Fading(int* isScreenFading, int* screenFadingIncrement);