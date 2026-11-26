#include "IR.h"
#include "BrickbreakerData.h"
#include "BrickbreakerData.h"
#include "AssetsManager.h"
//BB
void BallBuying(GameData* game,AssetsPack *ap) {
	if (IsKeyPressed(KEY_SPACE) && game->score >= 10) {
		game->score -= 10;
		addBall(&game->ballContainer, createBall((Vector2) { 160, 700 }, ap));
	}
}