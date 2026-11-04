#pragma once

#include "Input.h"

InputData createInputData()
{
	InputData res = {
		.paddleXMovement = 0.0,
		.ballMovement = (Vector2){0,0},
		.bottomWall = 0,
	};
	return res;
}

void clearInputData(InputData* previousInput)
{
	previousInput->paddleXMovement = 0;
	previousInput->ballMovement = (Vector2) { 0,0 };
}

void updateInputData(InputData* previousInput, int* drift)
{
	clearInputData(&*previousInput);
	updateInputDataWithKeyBoard(&*previousInput, drift);
}


void updateInputDataWithKeyBoard(InputData* currentInput, int* drift)
{
	bool left = IsKeyDown(KEY_LEFT);
	bool right = IsKeyDown(KEY_RIGHT);
	if (left && !right) {
		currentInput->paddleXMovement = -1;
	}
	else if (right && !left) {
		currentInput->paddleXMovement = 1;
	}
	else {
		currentInput->paddleXMovement = 0;
		drift = 1;
	}

	if (IsKeyPressed(KEY_B)) {
		(currentInput->bottomWall) = !(currentInput->bottomWall);
	}
	if (IsKeyPressed(KEY_R)) {
		currentInput->shouldRestart = true;
	}
}

	
void updateInputDataWithArduino(InputData* currentInput, SerialCom sCom)
{
	// TODO
}




