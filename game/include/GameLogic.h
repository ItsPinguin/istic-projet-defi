#pragma once

#include <raylib.h>
#include <raymath.h>

#include "BrickbreakerData.h"
#include "GeometryPrimitive.h"
#include "GeometryIntersection.h"
#include "Input.h"
#include "DrawingFunctions.h"

// Calcule la nouvelle version de la raquette après déplacement
// Paddle movePaddle(Paddle p, float paddleXMovement); // A DECOMMENTER // SIGNATURE A CHANGER

// Trandforme une balle en "MovingPoint"
// MovingPoint ballAsMP(Ball b); // A DECOMMENTER 
// // Trandforme une balle en "MovingCircle"
// MovingCircle ballAsMC(Ball b); // A DECOMMENTER 

// Déplace une balle. Plus tard, cette fonction mettera aussi à jour les briques tapées par la balle. 
// Ball moveBall(Ball b, Vector2 ballInputMovement, Paddle paddle, Brick brick); // A DECOMMENTER // SIGNATURE A CHANGER

// Calcule la première intersection entre la balle et l'environnement
//IntersectionData collide(Ball b, Paddle paddle, Brick brick); // A DECOMMENTER // SIGNATURE A CHANGER
// Calcule la première intersection entre la balle et les murs
//IntersectionData collideWall(Ball b, bool bottomWallOn); // A DECOMMENTER 
// Calcule la première intersection entre la balle et la raquette (si elle existe)
//IntersectionData collidePaddle(Ball b, Paddle paddle); // A DECOMMENTER 
// Calcule la première intersection entre la balle et une brique (si elle existe)
//IntersectionData collideBrick(Ball b, Brick brick); // A DECOMMENTER // SIGNATURE A CHANGER

// Vérifie si le niveau est fini. Peut aussi redémarer le jeu.
// void checkVictoryAndChangeLevel(GameData* game); // A DECOMMENTER 

// Déplace plusieurs balles
// void moveBalls(GameData* game); // A DECOMMENTER 
// Essaye de lancer une nouvelle balle à partir de la position de la raquette.
// void tryLaunchBall(GameData* game);  // A DECOMMENTER 

// Gère tout les aspects perméttant de mettre à jour la logique du jeu
// void updateGame(GameData* game); // A DECOMMENTER