#pragma once

#include "Button.h"
#include "GameLogic.h"

Button CreateButton(float x, float y, float width, float height, Color color) {
	return (Button) { true, false, color, 0, (ButtonText) { 0, 0, 0, 0 }, (Rectangle) { x, y, width, height }, 0,2 };
}

Button CreateButtonWithTexture(float x, float y, float width, float height, Texture2D* texture) {
	return (Button) { true, false, WHITE, texture, (ButtonText) { 0, 0, 0,0 }, (Rectangle) { x, y, width, height }, 0,2 };
}

Button CreateButtonWithText(float x, float y, float width, float height, Color color, ButtonText text) {
	return (Button) { true, false, color, 0, text, (Rectangle) { x, y, width, height }, 0, 2 };
}

void ChangeMenuWithButton(Rectangle buttonRect, char* menu, char newMenu) {
	if (CheckCollisionPointRec(GetMousePosition(), buttonRect)) {
		SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);

		if (IsMouseButtonPressed(0))
		{
			menu[0] = newMenu;
		}
	}
}
void ChangeSettingsWithButton(Button* button) {
	if (CheckCollisionPointRec(GetMousePosition(), button->rect)) {
		SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
		if (IsMouseButtonPressed(0)) {
			*(button->parameter) = !(*button->parameter);
		}
	}	
}

Button CreateButtonSettings(int id, char name[100], int* parameter) {

	Button temp = CreateButtonWithText((WIDTH * (9.f / 10.f)) - 10.f,  WIDTH / 7.5 * id , WIDTH / 10.f, WIDTH / 10.f, GREEN, (ButtonText) { -WIDTH * (9.f / 10.f) +20, 15, 30, BLACK, 0});
	strncpy(temp.textInfo.text, name, sizeof(temp.textInfo.text) - 1);
	temp.textInfo.text[sizeof(temp.textInfo.text) - 1] = '\0';
	temp.parameter = parameter;
	return temp;
}