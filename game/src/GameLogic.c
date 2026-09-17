#pragma once

#include "GameLogic.h"

Paddle movePaddle(Paddle p, float paddleXMovement)
{
	Paddle updatedPaddle = p;
	// TODO
	return updatedPaddle;
}

MovingPoint ballAsMP(Ball b)
{
	MovingPoint mp; // TODO
	return mp;
}

MovingCircle ballAsMC(Ball b)
{
	MovingCircle mc; // TODO
	return mc;
}

Ball moveBall(Ball b, Vector2 ballInputMovement, Paddle paddle, Brick brick)
{
	Ball updatedBall = b;
	// TODO
	return updatedBall;
}

IntersectionData collide(Ball b, Paddle paddle, Brick brick)
{
	IntersectionData interData;
	// TODO

	return interData;
}

IntersectionData collideWall(Ball b, bool bottomWallOn)
{
	IntersectionData interData;

	// TODO

	return interData;
}

IntersectionData collidePaddle(Ball b, Paddle paddle)
{
	IntersectionData interData;
	// TODO

	return interData;
}

IntersectionData collideBrick(Ball b, Brick brick)
{
	IntersectionData interData;
	// TODO

	return interData;
}

void checkVictoryAndChangeLevel(GameData* game) {
	// TODO
}

void moveBalls(GameData* game)
{
	// TODO
}

void tryLaunchBall(GameData* game)
{
	// TODO
}

void updateGame(GameData* game)
{
	// TODO
}






