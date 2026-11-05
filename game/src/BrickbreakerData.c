#include "BrickbreakerData.h"
#include "DrawingFunctions.h"
#include <time.h>
#include <stdlib.h>
// ----------------

Ball createBall(Vector2 startPos, AssetsPack* ap)
{
	Ball ball = {
	.pos = {startPos.x,startPos.y},
	.velocity = (Vector2){ 1., 1. },
	.radius = 20.0,
	.color = ORANGE,
	.speed = 100,
	.friction = 0.9,
	.lastBounce = clock() - 1000000,

	};
	if (ap != 0) {
		ball.texture = ap->ballTexture;
	}
	return ball;
}



// ----------------


Paddle createPaddle()
{
	Paddle paddle = (Paddle){
		.box = (RectangleV) { { 150,750 }, { 100,30 }},
		.arc = (CircularArc) { { 150,750 },75,220,320 },
		.friction = 0.275,
		.velocity = 0,
		.speed = 600,
		.color = RED,
		.isDriftOn = 1,
		.lastDrift = clock() - 1000000,
	};
	return paddle;
}


// ----------------


Brick createBrick(Vector2 topLeft, Vector2 size, Color color, int remainingHits)
{
	Brick brick = {
	.rect = (RectangleV) { topLeft,size },
	.color = targetBrickColor(&brick),
	.remainingHits = remainingHits,
	.spawnTime = clock(),
	.spawnSalt = (clock() + rand()) % 100,
	};
	return brick;
}

// ----------------

BrickContainer createBrickContainer()
{
	BrickContainer bc = {
		.size = 0
	};
	return bc;
}

void addBrick(BrickContainer* bc, Brick b)
{
	if (bc->size < BRICK_MAX_NUMBER) {
		bc->bricks[bc->size] = b;
		bc->size += 1;
	}
}

void removeBrick(BrickContainer* bc, int index)
{
	if (0 <= index && index < bc->size) {
		bc->bricks[index] = bc->bricks[bc->size - 1];
		bc->size -= 1;

	}
}


void removeDestroyedBricks(BrickContainer* brickContainer, GameData* game)
{
	int i = 0;
	while (i < brickContainer->size) {
		if (brickContainer->bricks[i].remainingHits == 0 && clock() - brickContainer->bricks[i].lastHit > 2000) {
			removeBrick(brickContainer, i);
		}
		else {
			i++;
		}
	}
	checkVictoryAndChangeLevel(game);
}


// ----------------

BallContainer createBallContainer()
{
	BallContainer bc = {
		.size = 0,
	};
	return bc;
}

void addBall(BallContainer* ballContainer, Ball b)
{	
	if (ballContainer->size < BRICK_MAX_NUMBER) {
		ballContainer->balls[ballContainer->size] = b;
		ballContainer->size += 1;
	}
}

void removeBall(BallContainer* ballContainer, int index)
{
	if (0 <= index && index < ballContainer->size) {
		ballContainer->balls[index] = ballContainer->balls[ballContainer->size - 1];
		ballContainer->size -= 1;

	}
}

void removeDeadBalls(BallContainer* ballContainer)
{
	int i = 0;	
	while (i < ballContainer->size) {
		if (ballContainer->balls[i].pos.y <= 0) {
			removeBall(ballContainer, i);
		}
		else {
			i++;
		}
	}
}



// ----------------

GameData createGame()
{
	GameData gd = (GameData){
		.ballContainer = createBallContainer(),
		.brickContainer = createLevel1(),
		.paddle = createPaddle(),
		.screenShake = (Vector2) { 0, 0 },
		.level = 1,
		.drawingData = createDrawingData(600, 800),
		.inputData = createInputData(),
		.menu = "C",
		};
	gd.ballContainer.balls[0].velocity = Vector2Normalize((Vector2) { -1.f, -0.2f });
	addBall(&gd.ballContainer, createBall((Vector2) { 750, 150 },0));

	gd.assetsRepository = createAssetsRepository(
		gd.ballContainer.balls[0].radius,	
		(Vector2) {gd.drawingData.target.texture.width, gd.drawingData.target.texture.height}, 
		(Vector2) {gd.paddle.box.dimension.x, gd.paddle.box.dimension.y}
	);
	gd.ballContainer.balls[0].texture = &gd.assetsRepository.textures[4];
	gd.paddle.texture = &gd.assetsRepository.textures[5];

	return gd;
}

DrawingData createDrawingData(int width, int height)
{
	DrawingData dd = (DrawingData){
		.target = LoadRenderTexture(width, height),
		.bloom = LoadRenderTexture(width, height),
	};
	return dd;
}


// ----------------

Vector2 getPositionInArrayArrangement(Vector2 startPos, Vector2 brickSize, int line, int column)
{
	Vector2 temp = Vector2Add(startPos, Vector2Multiply(brickSize, (Vector2) { column, line}));
	return temp;
}

BrickContainer createLevel1()
{
	BrickContainer bc =	createBrickContainer();
	Vector2 startPos2 = { 100, 0 };
	Vector2 size = { 100, 50 };

	for (int i = 0; i < NUMBER_OF_COLUMN; i++)
	{
		for (int j = 0; j < NUMBER_OF_LINE; j++){
			Vector2 pos = getPositionInArrayArrangement(startPos2, size, j, i);

			addBrick(&bc, createBrick(pos,size, BLUE, 1));
		}
	}
	return bc;
}

BrickContainer createLevel2()
{
	BrickContainer bc = createBrickContainer();
	Vector2 startPos2 = { 100, 0 };
	Vector2 size = { 100, 50 };
	for (int i = 0; i < NUMBER_OF_COLUMN; i++)
	{
		for (int j = 0; j < NUMBER_OF_LINE; j++) {
			Vector2 pos = getPositionInArrayArrangement(startPos2, size, j, i);
			addBrick(&bc, createBrick(pos, size, BLUE, 2));
		}
	}
	return bc;
}

BrickContainer createLevel(int level)
{
	BrickContainer bc = createBrickContainer();
	Vector2 startPos2 = { 100, 0 };
	Vector2 size = { 100, 50 };

	for (int i = 0; i < NUMBER_OF_COLUMN; i++)
	{
		for (int j = 0; j < NUMBER_OF_LINE; j++) {
			Vector2 pos = getPositionInArrayArrangement(startPos2, size, j, i);
			addBrick(&bc, createBrick(pos, size, BLUE, level));
			
		}
	}
	return bc;
}

void ChangeAssetsPack(GameData* gd, AssetsPack* ap) {
	gd->paddle.texture = ap->padTexture;
	for (int i = 0; i < gd->ballContainer.size; i++)
	{
		gd->ballContainer.balls[i].texture = ap->ballTexture;
	}
	gd->pack = *ap;
}



void manageArrow(Triangle* tri, Rectangle* rect,char* menu,char* lastMenu) {
	if (CheckCollisionPointTriangle(GetMousePosition(), tri->v1, tri->v2, tri->v3) || CheckCollisionPointRec(GetMousePosition(), *rect)) {
		DrawRectangleRec(*rect, BLUE);
		DrawTriangle(tri->v1, tri->v2, tri->v3, BLUE);
		if (IsMouseButtonDown(0)){
			menu[0] = *(lastMenu);
		}
	}
	else {
		DrawTriangle(tri->v1, tri->v2, tri->v3, RED);
		DrawRectangleRec(*rect, RED);
	}
}
