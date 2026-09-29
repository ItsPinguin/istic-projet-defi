#pragma once

#include <raylib.h>
#include <raymath.h>

#include "GeometryPrimitive.h"
#include "Input.h"

/*
 * Ce fichier contient les structures de données principales de notre jeu
 */

// ----------------

// Données d'une e
typedef struct {
	Vector2 pos ;
	Vector2 velocity;
	float radius ;
	Color color;
	float speed;
	float friction;
	long lastBounce;
	long lastDrift;
	Texture2D texture;
} Ball;


// Créer une balle avec les paramètres par défaut à la position indiquée.
Ball createBall(Vector2 startPos); // A DECOMMENTER


// ----------------

// Données de la raquette (paddle)
typedef struct Paddle {
	RectangleV box;
	long lastInput;
	float friction;
	float velocity;
	float speed;
	Texture2D texture;
	float circleRadius;
} Paddle;
typedef struct Paddle {
	RectangleV box;
	long lastInput;
	float friction;
	float velocity;
	float speed;
	Texture2D texture;
	float circleRadius;
} ;
// Créer une raqutte avec les paramètres par défaut.
// Paddle createPaddle(); // A DECOMMENTER

// ----------------

// Données d'une brique
typedef struct {
	RectangleV rect;
	Color color;
} Brick;

// Créer une brick avec les paramètres par défaut à la position indiquée et de taille indiquée.
// Brick createBrick(Vector2 topLeft, Vector2 size); // A DECOMMENTER

// ----------------

// Nombre max de briques
#define BRICK_MAX_NUMBER 40

/* Conteneur de brique 
 * Celui-ci contient un tableau de briques (bricks) et la taille de ce tableau (size)
 */
typedef struct {
	Brick bricks[BRICK_MAX_NUMBER];
	int size;
} BrickContainer;

// Creer un BrickContainer vide (size = 0)
BrickContainer createBrickContainer();
// Ajoute une brique a la fin d'un BrickContainer si possible
void addBrick(BrickContainer* brickContainer, Brick b);
// Supprime la brique situé à l'indice index 
void removeBrick(BrickContainer* brickContainer, int index);

// Supprime toutes les briques transparentes
void removeFadedBricks(BrickContainer* brickContainer);

// ----------------

// Nombre max de balles
#define BALL_MAX_NUMBER 40

/* Conteneur de balles
 * Celui-ci contient un tableau de balles (balls) et la taille de ce tableau (size)
 */
typedef struct {
	Ball balls[BALL_MAX_NUMBER];
	int size;
} BallContainer;

// Créer un BallContainer vide
// BallContainer createBallContainer(); // A DECOMMENTER 
// Ajoute une Ball dans un BallContainer
// void addBall(BallContainer* ballContainer, Ball b); // A DECOMMENTER 
// Supprime la Ball situé à l'indice donné
// void removeBall(BallContainer* ballContainer, int index); // A DECOMMENTER 

// Supprime les balles marquées 'toRemove'
// void removeDeadBalls(BallContainer* ballContainer); // A DECOMMENTER 


// ----------------
// ----------------


// Structure principale contenant quasiment toutes les données du jeu
typedef struct GameData {
	int remplaceMoi; // TODO
} GameData;

// Créer un nouveau jeu (niveau 0 et sans briques)
// GameData createGame(); // A DECOMMENTER 

/* Level creation */

// Donne la position du coin haut-gauche d'une brique placée sur une grille
// Vector2 getPositionInArrayArrangement(Vector2 startPos, Vector2 brickSize, int line, int column); // A DECOMMENTER 

// Creation des différents niveaux
// BrickContainer createLevel1(); // A DECOMMENTER 
// BrickContainer createLevel2(); // A DECOMMENTER 
// BrickContainer createLevel(int level); // A DECOMMENTER 



