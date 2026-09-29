#pragma once

#include <time.h>

#include "GameLogic.h" 

Paddle movePaddle(Paddle p, float paddleXMovement)
{
	Paddle updatedPaddle = p;
	if (paddleXMovement == 0) {
		updatedPaddle.lastInput = clock();
		updatedPaddle.velocity = p.velocity * (1 - p.friction);
	}
	else {
		updatedPaddle.velocity = paddleXMovement;
	}
	updatedPaddle.box.topLeft.x += p.velocity * GetFrameTime() * p.speed;

	if (left(updatedPaddle.box) < 0) {
			updatedPaddle.box.topLeft.x = 0;
		}
		else if (right(updatedPaddle.box) > GetScreenWidth()) {
			updatedPaddle.box.topLeft.x = GetScreenWidth() - p.box.dimension.x;
		}
	return updatedPaddle;
}

MovingPoint ballAsMP(Ball b)
{
	MovingPoint mp = (MovingPoint){b.pos, b.velocity};
	return mp;
}

MovingCircle ballAsMC(Ball b)
{
	MovingCircle mc = (MovingCircle){ b.pos, b.radius, b.velocity };
	return mc;
}

Ball moveBall(Ball b, Vector2 ballInputMovement, Paddle paddle, Brick brick)
{

	Ball updatedBall = b;
	float distanceAParcourir = updatedBall.speed * GetFrameTime();
	IntersectionData inter = collide(updatedBall, paddle, brick);

	if (inter.hasIntersection && inter.intersectionDistance <= distanceAParcourir)
	{
		updatedBall.pos = inter.intersectionPoint;
		updatedBall.velocity = inter.reflectedDirection;
		updatedBall.lastBounce = clock();
	}
	else {
		updatedBall.pos = Vector2Add(updatedBall.pos, Vector2Scale(updatedBall.velocity, distanceAParcourir));
	}
	return updatedBall;
}

IntersectionData collide(Ball b, Paddle paddle, Brick brick)
{
	IntersectionData interPaddle = collidePaddle(b, paddle);
	IntersectionData interData = closestCollisionData(collidePaddle(b, paddle), collideBrick(b, brick));
	interData = closestCollisionData(interData, collideWall(b, true));

	return interData;
}

IntersectionData collideWall(Ball b, bool bottomWallOn)
{
	MovingPoint mp = ballAsMP(b);
	SegmentedRectangle walls = getSegments((RectangleV) { { 0, 0 }, { 600, 800 } });
	IntersectionData inter = computeIntersectionVerticalSegment(mp, walls.left);
	inter = closestCollisionData(inter, computeIntersectionVerticalSegment(mp, walls.right));
	inter = closestCollisionData(inter, computeIntersectionHorizontalSegment(mp, walls.top));
	if (bottomWallOn) {
		inter = closestCollisionData(inter, computeIntersectionHorizontalSegment(mp, walls.bottom));
	}

	return inter;
}

IntersectionData collidePaddle(Ball b, Paddle paddle)
{
	//IntersectionData interData = computeIntersectionHorizontalSegment(ballAsMP(b), getSegments(paddle.box).top);
	IntersectionData interData = computeIntersectionRectangle(ballAsMP(b), paddle.box);
	//printf("%5.2f\n", paddle.box.topLeft.x);

	return interData;
}

IntersectionData collideBrick(Ball b, Brick brick)
{
	IntersectionData interData = computeIntersectionRectangleCircle(ballAsMC(b), brick.rect);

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






