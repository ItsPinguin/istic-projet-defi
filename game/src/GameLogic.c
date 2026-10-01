#pragma once

#include <time.h>

#include "GameLogic.h" 

void movePaddle(Paddle* p, float paddleXMovement)
{

	if (paddleXMovement == 0) {
		p->lastInput = clock();
		p->velocity = p->velocity * (1 - p->friction);
	}
	else {
		p->velocity = paddleXMovement;
	}
	p->arc.center.x += p->velocity * GetFrameTime() * p->speed;

	if (p->arc.center.x- p->arc.radius < 0) {
		p->arc.center.x = p->arc.radius;
		}
	else if (p->arc.center.x + p->arc.radius > GetScreenWidth()) {
		p->arc.center.x = GetScreenWidth() - p->arc.radius;
	}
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

void moveBall(Ball* b, Vector2 ballInputMovement, Paddle paddle, BrickContainer* brickContainer)
{

	
	float distanceAParcourir = b->speed * GetFrameTime();
	IntersectionData inter = collide(*b, paddle, brickContainer);

	if (inter.hasIntersection && inter.intersectionDistance <= distanceAParcourir)
	{
		b->pos = inter.intersectionPoint;
		b->velocity = inter.reflectedDirection;
		b->lastBounce = clock();
	}
	else {
		b->pos = Vector2Add(b->pos, Vector2Scale(b->velocity, distanceAParcourir));
	}
}

IntersectionData collide(Ball b, Paddle paddle, BrickContainer* brickContainer)
{
	IntersectionData interPaddle = collidePaddle(b, paddle);
	IntersectionData interBrick = collideBricks(b, brickContainer);
	IntersectionData interData = closestCollisionData(interPaddle, interBrick);
	interData = closestCollisionData(interData, collideWall(b, true));

	return interData;
}

IntersectionData collideWall(Ball b, bool bottomWallOn)
{
	MovingCircle mc = ballAsMC(b);
	SegmentedRectangle walls = getSegments((RectangleV) { {0, 0}, { 600, 800} });
	IntersectionData inter = computeIntersectionVerticalSegmentCircle(mc, walls.left);
	inter = closestCollisionData(inter, computeIntersectionVerticalSegmentCircle(mc, walls.right));
	inter = closestCollisionData(inter, computeIntersectionHorizontalSegmentCircle(mc, walls.top));
	if (bottomWallOn) {
		inter = closestCollisionData(inter, computeIntersectionHorizontalSegmentCircle(mc, walls.bottom));
	} 

	return inter;
}

IntersectionData collidePaddle(Ball b, Paddle paddle)
{
	//IntersectionData interData = computeIntersectionHorizontalSegment(ballAsMP(b), getSegments(paddle.box).top);
	IntersectionData interData = computeIntersectionCircularArcCircle(ballAsMC(b), paddle.arc);
	//printf("%5.2f\n", paddle.box.topLeft.x);

	return interData;
}

IntersectionData collideBrick(Ball b, Brick* brick)
{
	IntersectionData interData = computeIntersectionRectangleCircle(ballAsMC(b), brick->rect);

	return interData;
}

IntersectionData collideBricks(Ball b, BrickContainer* brickContainer) {
	IntersectionData interData = createIntersectionData();

	for (size_t i = 0; i < brickContainer->size; i++)
	{
		interData = closestCollisionData(interData, collideBrick(b, &brickContainer->bricks[i]));
	}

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






