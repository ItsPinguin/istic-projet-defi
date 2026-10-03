#include "DrawingFunctions.h"

#include <raylib.h>
#include <raymath.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>

#include "GeometryPrimitive.h"

void drawBall(Ball* b, Vector2 screenShake,int rotation)
{
	//DrawTextureEx(b.texture, Vector2Add((Vector2) { b.radius, -b.radius }, Vector2Add(b.pos, screenShake)),0, b.radius * 0.004, WHITE);
	// Define the rectangle defining where and how big the texture is drawn
	Rectangle destRec = (Rectangle){ b->pos.x + screenShake.x, b->pos.y + screenShake.y, b->texture.width, b->texture.height };

	// Define the origin relative to the destination rectangle (center rotation)
	Vector2 origin = { destRec.width / 2.0f, destRec.height / 2.0f };

	// Define the source rectangle (the part of the texture to use)
	Rectangle sourceRec = (Rectangle){ 0.0f, 0.0f, (float)b->texture.width, (float)b->texture.height };


	DrawTexturePro(b->texture, sourceRec, destRec, origin, rotation, WHITE);

}

void drawPaddle(Paddle* paddle,Vector2 screenShake)
{
	DrawCircleSector((Vector2) { paddle->arc.center.x + screenShake.x, paddle->arc.center.y + screenShake.y }, paddle->arc.radius, paddle->arc.startAngleDegree, paddle->arc.endAngleDegree, 100, paddle->color);
	
	//DrawTextureEx(paddle.texture, (Vector2) { paddle.box.topLeft.x + screenShake.x - paddle.circleRadius * 2, paddle.box.topLeft.y + screenShake.y }, 0, 2, WHITE);

}

void drawBrick(Brick* b,Vector2 screenShake)
{
	DrawRectangle(b->rect.topLeft.x + screenShake.x, b->rect.topLeft.y + screenShake.y, b->rect.dimension.x, b->rect.dimension.y, BLUE);
	DrawRectangleLinesEx((Rectangle) { 
		b->rect.topLeft.x + screenShake.x, 
		b->rect.topLeft.y + screenShake.y, 
		b->rect.dimension.x, 
		b->rect.dimension.y }, 1, BLACK);
}

// ----------------

void drawBricks(BrickContainer* bc, Vector2 screenShake)
{
	for (int i = 0; i< bc->size; i++)
	{
		drawBrick(&bc->bricks[i], screenShake); // :3
	}

}

void drawBalls(BallContainer* bc)
{
	// TODO
}

// ----------------

Color targetBrickColor(int hitLeft)
{
	return BLANK; // TODO
}

Color fadeToward(Color current, Color target, float fadeValue) {
	Vector4 currentAsV4 = ColorNormalize(current);
	Vector4 targetAsV4 = ColorNormalize(target);

	Vector4 res = Vector4Lerp(currentAsV4, targetAsV4, fadeValue);
	return ColorFromNormalized(res);
}


void fadeBricks(BrickContainer* bc, float fadeValue)
{
	// TODO
}

// ----------------


void drawRectangleWithText(const char* text, RectangleV rect, Color background) {
	// TODO
}



// ----------------


void drawGame(GameData* game,int rotation)
{
	int screenShakeDuration = 150;
	game->screenShake.x = max((rand() / (double)0x7fff) * ((game-> ball.lastBounce - clock() + screenShakeDuration) / (double)screenShakeDuration), 0) * 20;
	game->screenShake.y = max((rand() / (double)0x7fff) * ((game->	ball.lastBounce - clock() + screenShakeDuration) / (double)screenShakeDuration), 0) * 20;

	drawBall(&game->ball, game->screenShake, rotation);
	drawPaddle(&game->paddle, game->screenShake);
	drawBricks(&game->brickContainer, game->screenShake);
}