#pragma once



//#include <raylib.h>
//#include <raymath.h>

#include "BrickbreakerData.h"


// ----------------

void drawBall(Ball b); // A DECOMMENTER
void drawPaddle(Paddle p, Vector2 screenShake); // A DECOMMENTER
void drawBrick(Brick b); // A DECOMMENTER
void drawBall(Ball ball,Vector2 screenShake);//, int rotation);
void drawPaddle(Paddle paddle, Vector2 screenShake);//, int rotation);
void drawBrick(Brick brick, Vector2 screenShake);//, int rotation);

// ----------------

// void drawBricks(BrickContainer* bc); // A DECOMMENTER
// void drawBalls(BallContainer * bc); // A DECOMMENTER

// ----------------

// Calcule la couleur associé au nombre de coup restant pour détruire la brique
// Color targetBrickColor(int hitLeft); // A DECOMMENTER

// Rapproche une couleur d'une autre. 
// La couleur renvoyée correspond à un entre-deux entre current et target. 
// Plus fadeValue est proche de 1, plus le résultat est proche de target.
Color fadeToward(Color current, Color target, float fadeValue);

// Rapproche la couleur de chaque brique de la couleur correspondant à leur hitLeft
// void fadeBricks(BrickContainer* bc, float fadeValue); // A DECOMMENTER

// ----------------

// Dessine un rectangle contenant un texte.
// void drawRectangleWithText(const char* text, RectangleV rect, Color background); // A DECOMMENTER

// ----------------

// void drawGame(GameData* game); // A DECOMMENTER
