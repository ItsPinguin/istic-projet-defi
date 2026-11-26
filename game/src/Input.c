#pragma once

#include "Input.h"
#include <stdio.h>
#include "libserialport.h"
#include "ArduinoComP1DEFI.h"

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

void updateInputData(InputData* previousInput, int* drift, SerialCom sCom)
{
	clearInputData(&*previousInput);
	updateInputDataWithKeyBoard(&*previousInput, drift);
	//updateInputDataWithArduino(&*previousInput, sCom);
	previousInput->paddleXMovement = fmax(fmin(previousInput->paddleXMovement, 1.0), -1.0);
}


void updateInputDataWithKeyBoard(InputData* currentInput, int* drift)
{
	bool left = IsKeyDown(KEY_LEFT);
	bool right = IsKeyDown(KEY_RIGHT);
	if (left && !right) {
		currentInput->paddleXMovement += -1;
	}
	else if (right && !left) {
		currentInput->paddleXMovement += 1;
	}
	else {
		currentInput->paddleXMovement = 0;
		*drift = 1;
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
	if (sCom.p_aCom->ok != 1) return;
	char* message = arduinoReceiveLatestNewMsg(sCom, '<', '>');
	if (!message) return;
	int data_x;
	int data_y;
	int status = sscanf(message, "<%d,%d>", &data_x, &data_y);
	currentInput->paddleXMovement += data_x / 512.0 - 1.0;
}




