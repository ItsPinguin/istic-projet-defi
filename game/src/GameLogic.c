#pragma once

#include <time.h>

#include "GameLogic.h" 

void movePaddle(Paddle* p, float paddleXMovement)
{

	if (-0.05 < paddleXMovement && paddleXMovement < 0.05) {
		p->lastInput = clock();
		p->velocity = p->velocity * (1 - p->friction);
	}
	else {
		p->velocity = paddleXMovement;
	}

	p->arc.center.x += p->velocity * GetFrameTime() * p->speed;

	if (p->arc.center.x- p->arc.radius*sin(p->arc.startAngleDegree-180) < 0) {
		p->arc.center.x = p->arc.radius * sin(p->arc.startAngleDegree - 180);
		}
	else if (p->arc.center.x + p->arc.radius * sin(360- p->arc.endAngleDegree ) > GetScreenWidth()) {
		p->arc.center.x = GetScreenWidth() - p->arc.radius * sin(360 - p->arc.endAngleDegree);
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

void moveBall(GameData* game, int i)
{	
	float distanceAParcourir = game->ballContainer.balls[i].speed*GetFrameTime();

	while (distanceAParcourir > 0) {
		IntersectionData inter = collide(game, i);
		if (inter.hasIntersection && inter.intersectionDistance <= distanceAParcourir)
		{
			game->ballContainer.balls[i].pos = inter.intersectionPoint;
			game->ballContainer.balls[i].velocity = inter.reflectedDirection;
			if (inter.hittenBrickOrNULL) {
				game->score++;
				game->ballContainer.balls[i].speed = game->ballContainer.balls[i].speed * 2.05;
				inter.hittenBrickOrNULL->remainingHits--;
				inter.hittenBrickOrNULL->color = BLANK;
				inter.hittenBrickOrNULL->lastHit = clock();
				game->ballContainer.balls[i].lastBounce = clock();
			}
			distanceAParcourir -= inter.intersectionDistance;
		}
		else {
			game->ballContainer.balls[i].pos = Vector2Add(game->ballContainer.balls[i].pos, Vector2Scale(game->ballContainer.balls[i].velocity, distanceAParcourir));
			distanceAParcourir = 0;
		}
	}
}

IntersectionData collide(GameData* game,int i)
{
	IntersectionData interPaddle = collidePaddle(game->ballContainer.balls[i], game->paddle);
	IntersectionData interBrick = collideBricks(game->ballContainer.balls[i], &game->brickContainer);
	IntersectionData interData = closestCollisionData(interPaddle, interBrick);
	interData = closestCollisionData(interData, collideWall(game->ballContainer.balls[i], game->inputData.bottomWall));
	
	return interData;
}

IntersectionData collideWall(Ball b, int bottomWallOn)
{
	MovingCircle mc = ballAsMC(b);
	SegmentedRectangle walls = getSegments((RectangleV) { {0, 0}, { WIDTH, HEIGHT} });
	IntersectionData inter = computeIntersectionVerticalSegmentCircle(mc, walls.left);
	inter = closestCollisionData(inter, computeIntersectionVerticalSegmentCircle(mc, walls.right));
	inter = closestCollisionData(inter, computeIntersectionHorizontalSegmentCircle(mc, walls.top));
	if (bottomWallOn == 1) {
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
	if (brick->remainingHits <= 0) {
		return createIntersectionData();
	}
	
	IntersectionData interData = computeIntersectionRectangleCircle(ballAsMC(b), brick->rect);
	interData.hittenBrickOrNULL = brick;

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
	if (game->inputData.shouldRestart) {
		game->brickContainer = createLevel(game->level);
		game->inputData.shouldRestart = false;
	}
	if (game->brickContainer.size == 0 || game->inputData.shouldRestart) {
		game->level++;
		game->brickContainer = createLevel(game->level);
	}
}

void moveBalls(GameData* game)
{
	for (int i = 0; i < game->ballContainer.size; i++)
	{
		moveBall(game, i);
	}
}

void tryLaunchBall(GameData* game)
{
	// TODO
}

void updateGame(GameData* game)
{
	updateInputData(&game->inputData, &game->ball.lastDrift);
	moveBall(game);
	movePaddle(&game->paddle, game->inputData.paddleXMovement);
	moveBalls(game);
	removeDestroyedBricks(&game->brickContainer,game);
}






