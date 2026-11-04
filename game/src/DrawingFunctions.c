#include "DrawingFunctions.h"

#include <raylib.h>
#include <raymath.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include "Button.h"

#include "EasingFunctions.h"
#include "GeometryPrimitive.h"
#include "AssetsManager.h"

// ----------------
// Effects inspirations from `Juice it or lose it` --> https://www.youtube.com/watch?v=Fy0aCDmgnxg
//
// ----------------

void drawBall(Ball* b, Vector2 screenShake)
{
	//DrawTextureEx(b.texture, Vector2Add((Vector2) { b.radius, -b.radius }, Vector2Add(b.pos, screenShake)),0, b.radius * 0.004, WHITE);
	// Define the rectangle defining where and how big the texture is drawn
	Rectangle destRec = (Rectangle){ b->pos.x + screenShake.x, b->pos.y + screenShake.y, b->texture->width, b->texture->height };

	// Define the origin relative to the destination rectangle (center rotation)
	Vector2 origin = { destRec.width / 2.0f, destRec.height / 2.0f };

	// Define the source rectangle (the part of the texture to use)
	Rectangle sourceRec = (Rectangle){ 0.0f, 0.0f, (float)b->texture->width, (float)b->texture->height };


	DrawTexturePro(*(b->texture), sourceRec, destRec, origin, b->rotation, WHITE);

}

void drawPaddle(Paddle* paddle,Vector2 screenShake)
{
	DrawCircleSector((Vector2) { paddle->arc.center.x + screenShake.x, paddle->arc.center.y + screenShake.y }, paddle->arc.radius, paddle->arc.startAngleDegree, paddle->arc.endAngleDegree, 100, paddle->color);
	drawRotatingTexture(paddle->texture, (Vector2) { paddle->arc.center.x -2*paddle->circleRadius+ screenShake.x, paddle->arc.center.y - 2*paddle->circleRadius + screenShake.y }, 180);
	//DrawTextureEx(paddle->texture, (Vector2) { paddle->arc.center.x+ paddle->arc.radius + screenShake.x, paddle->arc.center.y + screenShake.y }, 180, 2, WHITE);

}

void drawBrick(DrawingData* drawingData, Brick* b,Vector2 screenShake)
{
	int x = b->rect.topLeft.x + screenShake.x;
	int y = b->rect.topLeft.y + screenShake.y;
	long timeSinceSpawn = clock() - b->spawnTime - 350; // - 300 to wait for fade in
	if (timeSinceSpawn < 3000)
	{
		y += 500.0 * easeOutElastic(
			((float)(timeSinceSpawn)) / (1000.0 * (b->spawnSalt / 60.0))
		) - 500.0;
		//y += 100.0 * easeInCubic(0.5) - 100.0;
	}
	BeginTextureMode(drawingData->target);
	DrawRectangle(
		x, 
		y, 
		b->rect.dimension.x, 
		b->rect.dimension.y, 
		b->color);


	long timeSinceLastHit = clock() - b->lastHit;
	bool shouldBlink = timeSinceLastHit < 600 && timeSinceLastHit % 200 < 100;
	EndTextureMode();

	BeginTextureMode(drawingData->bloom);
	DrawRectangleLinesEx((Rectangle) { 
		x, 
		y, 
		b->rect.dimension.x, 
		b->rect.dimension.y }, 
		shouldBlink ? 4 : 2, 
		shouldBlink ? WHITE : BLACK
		);
	EndTextureMode();
}

// ----------------

void drawBricks(DrawingData* drawingData, BrickContainer* bc, Vector2 screenShake)
{
	fadeBricks(bc, 0.1);
	for (int i = 0; i< bc->size; i++)
	{
		drawBrick(drawingData, &bc->bricks[i], screenShake);
	}

}

void drawBalls(BallContainer* bc, Vector2 screenShake)
{
	for (int i = 0; i < bc->size; i++)
	{
		drawBall(&bc->balls[i], screenShake);
	}
}

// ----------------

Color targetBrickColor(Brick* brick)
{
	switch (brick->remainingHits) {
	case 0:
		return BLANK;
	case 1:
		return RED;
	case 2:
		return ORANGE;
	case 3:
		return YELLOW;
	case 4:
		return GREEN;
	default:
		return BLUE;
	}
}

Color fadeToward(Color current, Color target, float fadeValue) {
	Vector4 currentAsV4 = ColorNormalize(current);
	Vector4 targetAsV4 = ColorNormalize(target);

	Vector4 res = Vector4Lerp(currentAsV4, targetAsV4, fadeValue);
	return ColorFromNormalized(res);
}


void fadeBricks(BrickContainer* bc, float fadeValue)
{
	for (int i = 0; i < bc->size; i++)
	{
		bc->bricks[i].color = fadeToward(bc->bricks[i].color, targetBrickColor(&bc->bricks[i]), fadeValue);
	}
}

// ----------------


void drawRectangleWithText(const char* text, RectangleV rect, Color background) {
	// TODO
}



// ----------------


void drawGame(GameData* game)
{
	int screenShakeDuration = 150;
	for (int i = 0; i < game->ballContainer.size; i++)
	{
		game->screenShake.x = max((rand() / (double)0x7fff) * ((game->ballContainer.balls[i].lastBounce - clock() + screenShakeDuration) / (double)screenShakeDuration), 0) * 20;
		game->screenShake.y = max((rand() / (double)0x7fff) * ((game->ballContainer.balls[i].lastBounce - clock() + screenShakeDuration) / (double)screenShakeDuration), 0) * 20;
	}
	drawBricks(&game->drawingData, &game->brickContainer, game->screenShake);

	DrawTextureRec(
		game->drawingData.target.texture,
		(Rectangle) {
		0, 0,
			(float)game->drawingData.target.texture.width,
			(float)-game->drawingData.target.texture.height
	}, (Vector2) { 0, 0 }, WHITE);

	BeginShaderMode(game->assetsRepository.shaders[0]);
		DrawTextureRec(
			game->drawingData.bloom.texture, 
			(Rectangle) { 0, 0, 
				(float)game->drawingData.bloom.texture.width, 
				(float)-game->drawingData.bloom.texture.height 
		}, (Vector2) { 0, 0 }, WHITE);
	EndShaderMode();


	BeginDrawing();

	drawBalls(&game->ballContainer.balls, game->screenShake);

	drawPaddle(&game->paddle, game->screenShake);
	BeginTextureMode(game->drawingData.target);
	ClearBackground(BLANK);
	EndTextureMode();


	BeginTextureMode(game->drawingData.bloom);
	ClearBackground(BLANK);
	EndTextureMode();
	DrawFPS(10, 90);

}


void drawRotatingTexture(Texture2D* texture, Vector2 pos,int rotation) {
	Rectangle destRec = (Rectangle){ pos.x +texture->width / 2.0f,pos.y + texture->height/2.0f ,texture->width,texture->height };

	// Define the origin relative to the destination rectangle (center rotation)
	Vector2 origin = { destRec.width / 2.0f, destRec.height/2.0f };

	// Define the s,ource rectangle (the part of the texture to use)
	Rectangle sourceRec = (Rectangle){ 0.0f, 0.0f, (float)texture->width, (float)texture->height };


	DrawTexturePro(*texture, sourceRec, destRec, origin, rotation, WHITE);
}

void drawButton(Button* button) {
	if (button->isRendered) {
		if (button->texture == 0) {
			if (button->parameter == 2) {
				if (CheckCollisionPointRec(GetMousePosition(), button->rect)) {
					SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
					DrawRectangleRec((Rectangle) { button->rect.x, button->rect.y, button->rect.width, button->rect.height }, (Color) { button->color.g + 100, button->color.g + 10, button->color.b + 10, button->color.a - 100 });
				}
				else {
					DrawRectangleRec((Rectangle) { button->rect.x, button->rect.y, button->rect.width, button->rect.height }, button->color);
				}
			}
			else {
				if (*(button->parameter) == 1) {
					DrawRectangleRec((Rectangle) { button->rect.x, button->rect.y, button->rect.width, button->rect.height }, LIME);
				}
				else if (*(button->parameter) == 0) {
					DrawRectangleRec((Rectangle) { button->rect.x, button->rect.y, button->rect.width, button->rect.height }, RED);
				}
			}
			if (button->textInfo.text != 0) {
				DrawText(button->textInfo.text, button->rect.x + button->textInfo.offsetX, button->rect.y + button->textInfo.offsetY, button->textInfo.fontSize, button->textInfo.textColor);
			}
		}
		else {
			DrawTexture(*button->texture, button->rect.x, button->rect.y, RAYWHITE);
		}
	}
}
void drawButtonRotating(Button* button) {
	if (CheckCollisionPointRec(GetMousePosition(), button->rect)) {
		SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);

		button->rotation += 2;

	}drawRotatingTexture(button->texture, (Vector2) { button->rect.x, button->rect.y }, button->rotation);
}


