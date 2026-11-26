
#include <time.h>
#include "Button.h"
#include "BrickbreakerData.h"
#include "GameLogic.h"
#include <string.h>
#include <stdio.h>





Button CreateButton(float x, float y, float width, float height, Color color) {
	return (Button) { true, false, color, 0, (ButtonText) { 0, 0, 0, 0 }, (Rectangle) { x, y, width, height }, 0,NULL };
}

Button CreateButtonWithTexture(float x, float y, float width, float height, Texture2D* texture) {
	return (Button) { true, false, WHITE, texture, (ButtonText) { 0, 0, 0,0 }, (Rectangle) { x, y, width, height }, 0, NULL};
}

Button CreateButtonWithText(float x, float y, float width, float height, Color color, ButtonText text) {
	return (Button) { true, false, color, 0, text, (Rectangle) { x, y, width, height }, 0,	NULL };
}

void ChangeMenuWithButton(Rectangle buttonRect, char** menu, char newMenu[100], char** lastMenu, int* timeSinceLastMenuChange) {
	if (CheckCollisionPointRec(GetMousePosition(), buttonRect)) {
		SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
		if (IsMouseButtonPressed(0) && *timeSinceLastMenuChange+200 < clock())
		{
			*timeSinceLastMenuChange = clock();
			char* temp = *menu;
			*menu = newMenu;
			if (strcmp(temp, "Settings")==1) {
				*lastMenu = "Start";
			}
			else {
				*lastMenu = temp;
			}
		}
	}
}
void ChangeSettingsWithButton(Button* button, int *timeSinceLastMenuChange) {
	if (CheckCollisionPointRec(GetMousePosition(), button->rect)) {
		SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
		if (IsMouseButtonPressed(0)&& *timeSinceLastMenuChange>200) {
			*(button->parameter) = !(*button->parameter);
		}
	}
}

void manageArrow(Triangle* tri, Rectangle* rect, char** menu, char** lastMenu, int* timeSinceLastMenuChange) {
	if (CheckCollisionPointTriangle(GetMousePosition(), tri->v1, tri->v2, tri->v3) || CheckCollisionPointRec(GetMousePosition(), *rect)) {
		DrawRectangleRec(*rect, BLUE);
		DrawTriangle(tri->v1, tri->v2, tri->v3, BLUE);
		if (IsMouseButtonPressed(0) && *timeSinceLastMenuChange + 200 < clock())
		{
			*timeSinceLastMenuChange = clock();
			char* temp = *menu;
			*menu = *lastMenu;
			if (temp == "Settings") {
				*lastMenu = "Start";
			}
			else {
				*lastMenu = temp;
			}
		}
	}
	else {
		DrawTriangle(tri->v1, tri->v2, tri->v3, RED);
		DrawRectangleRec(*rect, RED);
	}
}
void CreateButtonArray(GameData* game, Button buttonSettingArray[NUMBER_OF_BUTTON_SETTINGS], Button ButtonArray[2], int* isHitboxShown, int* isIROn) {
	ButtonArray[0] = CreateButtonWithTexture(WIDTH * (15.0 / 16.0), 0, WIDTH / 16.0, WIDTH / 16.0, &game->assetsRepository.textures[8]);
	ButtonArray[1] = CreateButtonWithText(WIDTH / 3.f, HEIGHT / 1.3f, WIDTH / 3.f, HEIGHT / 10.f, LIME, (ButtonText) { WIDTH / 10.5, HEIGHT / 32, 30, WHITE, "Start" });
	buttonSettingArray[0] = CreateButtonSettings(1, "Hitbox", isHitboxShown);
	buttonSettingArray[1] = CreateButtonSettings(2, "Drift", &game->paddle.isDriftOn);
	buttonSettingArray[2] = CreateButtonSettings(3, "Bottom wall", &game->inputData.bottomWall);
	buttonSettingArray[3] = CreateButtonSettings(4, "Idée Révolutionnaire", isIROn);
}


Button CreateButtonSettings(int id, char name[100], int* parameter) {

	Button temp = CreateButtonWithText((WIDTH * (9.f / 10.f)) - 10.f,  WIDTH / 7.5 * id , WIDTH / 10.f, WIDTH / 10.f, GREEN, (ButtonText) { -WIDTH * (9.f / 10.f) +20, 15, 30, BLACK, 0});
	strncpy(temp.textInfo.text, name, sizeof(temp.textInfo.text) - 1);
	temp.textInfo.text[sizeof(temp.textInfo.text) - 1] = '\0';
	temp.parameter = parameter;
	return temp;
}