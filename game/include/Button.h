#pragma once

#include <raylib.h>
#include <raymath.h>
typedef struct ButtonText {
	float offsetX;
	float offsetY;
	float fontSize;
	Color textColor;
	char text[10];
	
}ButtonText;

typedef struct Button {
	bool isRendered;//Non utilisé
	bool isSelected;//Non utilisé 
	Color color;
	Texture2D* texture;
	ButtonText textInfo;
	Rectangle rect;
	int rotation;
	bool parameter;
}Button;



Button CreateButton(float x, float y, float width, float height, Color color);
Button CreateButtonWithTexture(float x, float y, float width, float height, Texture2D* texture);
Button CreateButtonWithText(float x, float y, float width, float height, Color color, ButtonText text);
Button CreateButtonSettings(int id, char name[10], bool parameter);
void ChangeMenuWithButton(Rectangle buttonRect, char* menu, char newMenu);
void ChangeSettingsWithButton(Button* button);