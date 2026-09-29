#include "DrawingFunctions.h"

#include <raylib.h>
#include <raymath.h>

#include "GeometryPrimitive.h"

void drawBall(Ball b) {
	// TODO
}

void drawPaddle(Paddle paddle,Vector2 screenShake)
{
	DrawTextureEx(paddle.texture, (Vector2) { paddle.box.topLeft.x + screenShake.x - paddle.circleRadius * 2, paddle.box.topLeft.y + screenShake.y }, 0, 2, WHITE);

}

void drawBrick(Brick b)
{
	// TODO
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