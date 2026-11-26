#pragma once
#include <stdbool.h> 
#include <raylib.h>
#include <raymath.h>
#include "Constant.h"
#include "BrickbreakerData.h"
typedef struct {
	float offsetX;
	float offsetY;
	float fontSize;
	Color textColor;
	char text[100];
}ButtonText;

typedef struct {
	bool isRendered;//Non utilisé
	bool isSelected;//Non utilisé 
	Color color;
	Texture2D* texture;
	ButtonText textInfo;
	Rectangle rect;
	int rotation;
	int* parameter;
}Button;



Button CreateButton(float x, float y, float width, float height, Color color);
Button CreateButtonWithTexture(float x, float y, float width, float height, Texture2D* texture);
Button CreateButtonWithText(float x, float y, float width, float height, Color color, ButtonText text);
Button CreateButtonSettings(int id, char name[100], int* parameter);
void ChangeMenuWithButton(Rectangle buttonRect, char** menu, char newMenu[100], char** lastMenu, int* timeSinceLastMenuChange);
void ChangeSettingsWithButton(Button* button, int *timeSinceLastMenuChange);
typedef struct Triangle {
	Vector2 v1;
	Vector2 v2;
	Vector2 v3;
}Triangle;
void manageArrow(Triangle* tri, Rectangle* rect, char** menu, char** lastMenu, int* timeSinceLastMenuChange);
void CreateButtonArray(GameData	*game, Button buttonSettingArray[NUMBER_OF_BUTTON_SETTINGS], Button ButtonArray[2], int* isHitboxShown, int* isIROn);