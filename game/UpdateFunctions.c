

#include "UpdateFunctions.h"

void updateJeu(GameData* game,double padInputMovement, int isIROn,AssetsPack* voiturePack, Button* ButtonArray) {

	ButtonArray[0].texture = &game->assetsRepository.textures[8];
	ChangeMenuWithButton(ButtonArray[0].rect, &game->menu, "Settings", &game->lastMenu, &game->timeSinceLastMenuChange);
	for (int i = 0; i < game->ballContainer.size; i++) {
		game->ballContainer.balls[i].rotation += 2;
		if (IsKeyDown(KEY_S)) {
			game->ballContainer.balls[i].speed *= 5;
		}
	}
	int drift = 0;
	updateInputDataWithKeyBoard(&game->inputData, &drift);
	if ((drift == 1) && game->paddle.velocity > 0.2 && clock() - game->paddle.lastDrift > 350) {
		if (IsSoundPlaying(game->assetsRepository.sounds[1])) {
			PauseSound(game->assetsRepository.sounds[1]);
		}
		PlaySound(game->assetsRepository.sounds[1]);
		game->paddle.lastDrift = clock();
		if (IsSoundPlaying(game->assetsRepository.sounds[1]) && fabs(padInputMovement) != 1.0) {
			SetSoundVolume(game->assetsRepository.sounds[1], fabs(padInputMovement));
		}
	}
	if (isIROn) {
		BallBuying(game, voiturePack);
	}updateGame(game);


	if (IsKeyPressed('P')){
		game->menu = "Pause";
		PlaySound(game->assetsRepository.sounds[3]);
	}
}


void updatePause(GameData* game,int* cursorSlot,int* lastInputTime) {
	long shouldInput = clock() - *lastInputTime > 150;
	if (shouldInput) {
		if (IsKeyDown(KEY_RIGHT) && shouldInput) {
			*cursorSlot = ++(*cursorSlot) % (27);
			*lastInputTime = clock();
		}
		if (IsKeyDown(KEY_LEFT)) {
			*cursorSlot = (*cursorSlot + 26) % (27); //-1
			*lastInputTime = clock();
		}
		if (IsKeyDown(KEY_DOWN)) {
			*cursorSlot = (*cursorSlot + 3) % (27);
			*lastInputTime = clock();
		}
		if (IsKeyDown(KEY_UP)) {
			*cursorSlot = (*cursorSlot + 24) % (27); //<=> -3
			*lastInputTime = clock();
		}
	}
	if (*cursorSlot == 0 && IsKeyPressed(KEY_ENTER)) {
		game->paddle.texture = &game->assetsRepository.textures[0];
	}
	if (*cursorSlot == 1 && IsKeyPressed(KEY_ENTER)) {
		game->paddle.texture = &game->assetsRepository.textures[1];
	}
	if (IsKeyPressed('P')) {
		game->menu = "Jeu";
		PlaySound(game->assetsRepository.sounds[2]);
	}
}
void updateStart(GameData* game,Button* ButtonArray, int* isScreenFading) {
	ChangeMenuWithButton(ButtonArray[0].rect, &game->menu, "Settings", &game->lastMenu, &game->timeSinceLastMenuChange);
	ButtonArray[0].texture = &game->assetsRepository.textures[9];

	if (CheckCollisionPointRec(GetMousePosition(), ButtonArray[1].rect)) {
		if (IsMouseButtonPressed(0)) {
			game->menu = "Jeu";
			*isScreenFading = 1;
			for (int i = 0; i < game->ballContainer.size; i++) {
				game->ballContainer.balls[i].pos = (Vector2){ 150 + i * 10, 700 };
			}
			game->brickContainer = createLevel1();
			game->lastMenu = "Start";
		}
	}
}