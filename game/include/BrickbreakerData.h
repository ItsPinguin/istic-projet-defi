                     #pragma once

#include <raylib.h>
#include <raymath.h>
#include "AssetsManager.h"
#include "GeometryPrimitive.h"
#include "Input.h"
#include "AssetsManager.h"

/*
 * Ce fichier contient les structures de données principales de notre jeu
 */

// Ball
typedef struct {
	Vector2 pos ;
	Vector2 velocity;
	float radius ;
	Color color;
	float speed;
	float friction;
	long lastBounce;

	Texture2D* texture;
	int rotation;
} Ball;


// Créer une balle avec les paramètres par défaut à la position indiquée.
Ball createBall(Vector2 startPos, AssetsPack* ap);


// Paddle
typedef struct Paddle {
	CircularArc arc;
	RectangleV box;
	long lastInput;
	float friction;
	float velocity;
	float speed;
	Texture2D* texture;
	Color color;
	float circleRadius;
	int isDriftOn;
	long lastDrift;
} Paddle;
// Créer une raqutte avec les paramètres par défaut.
Paddle createPaddle(); // A DECOMMENTER

// ----------------

// Brick
typedef struct {
	RectangleV rect;
	Color color;
	int remainingHits;
	long lastHit;
	long spawnTime;
	long spawnSalt;
} Brick;

// Créer une brick avec les paramètres par défaut à la position indiquée et de taille indiquée.

// ----------------
Brick createBrick(Vector2 topLeft, Vector2 size, Color color, int remainingHits);
// Nombre max de briques
#define NUMBER_OF_COLUMN 4
#define NUMBER_OF_LINE 10
#define BRICK_MAX_NUMBER NUMBER_OF_COLUMN*NUMBER_OF_LINE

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
BallContainer createBallContainer(); // A DECOMMENTER 
// Ajoute une Ball dans un BallContainer
void addBall(BallContainer* ballContainer, Ball b); // A DECOMMENTER 
// Supprime la Ball situé à l'indice donné
void removeBall(BallContainer* ballContainer, int index); // A DECOMMENTER 

// Supprime les balles marquées 'toRemove'
void removeDeadBalls(BallContainer* ballContainer); // A DECOMMENTER 


// ----------------
// ----------------

typedef struct DrawingData {
	RenderTexture2D target;
	RenderTexture2D bloom;
} DrawingData;

DrawingData createDrawingData(int width, int height);

// Structure principale contenant quasiment toutes les données du jeu
typedef struct GameData {
	BallContainer ballContainer;
	BrickContainer brickContainer;
	Paddle paddle;
	Vector2 screenShake;
	int level;
	AssetsRepository assetsRepository;
	DrawingData drawingData;
	int score;
	AssetsPack pack;
	InputData inputData;
	char menu;
	char lastMenu;
	SerialCom sCom;
} GameData;
void removeDestroyedBricks(BrickContainer* brickContainer, GameData* game);

// Créer un nouveau jeu (niveau 0 et sans briques)
GameData createGame();

/* Level creation */

// Donne la position du coin haut-gauche d'une brique placée sur une grille
Vector2 getPositionInArrayArrangement(Vector2 startPos, Vector2 brickSize, int line, int column); // A DECOMMENTER 

// Creation des différents niveaux
BrickContainer createLevel1(); // A DECOMMENTER 
BrickContainer createLevel2(); // A DECOMMENTER 
BrickContainer createLevel(int level); // A DECOMMENTER 



void ChangeAssetsPack(GameData* gd, AssetsPack* ap);

typedef struct Triangle {
	Vector2 v1;
	Vector2 v2;
	Vector2 v3;
}Triangle;
void manageArrow(Triangle* tri, Rectangle* rect, char* menu, char* lastMenu);