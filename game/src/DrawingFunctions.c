#include "DrawingFunctions.h"

#include <raylib.h>
#include <raymath.h>

#include "GeometryPrimitive.h"

void drawBall(Ball b, Vector2 screenShake) {
	DrawTextureEx(b.texture, Vector2Add((Vector2) { b.radius, -b.radius }, Vector2Add(b.pos, screenShake)), 0, b.radius * 0.004, WHITE);

}

void drawPaddle(Paddle paddle,Vector2 screenShake)
{
/*Paddle (DO NOT REMOVE IT SIR*)/
	DrawCircle(paddle.box.topLeft.x + screenShake.x, paddle.box.topLeft.y + paddle.circleRadius + screenShake.y, paddle.circleRadius, padCircleColor);
	DrawCircle(paddle.box.topLeft.x + paddle.box.dimension.x + screenShake.x, paddle.box.topLeft.y + paddle.circleRadius + screenShake.y, paddle.circleRadius, padCircleColor);
	DrawRectangle(paddle.box.topLeft.x + screenShake.x, paddle.box.topLeft.y + screenShake.y, paddle.box.dimension.x, paddle.box.dimension.y, padColor);
*/
	DrawTextureEx(paddle.texture, (Vector2) { paddle.box.topLeft.x + screenShake.x - paddle.circleRadius * 2, paddle.box.topLeft.y + screenShake.y }, 0, 2, WHITE);

}

void drawBrick(Brick b,Vector2 screenShake)
{
	DrawRectangle(b.rect.topLeft.x + screenShake.x, b.rect.topLeft.y + screenShake.y, b.rect.dimension.x, b.rect.dimension.y, BLUE);

}

// ----------------

void drawBricks(BrickContainer* bc)
{
	// TODO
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


void drawGame(GameData* game)
{
	// TODO
}