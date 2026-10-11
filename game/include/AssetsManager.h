#pragma once

#include <raylib.h>
#include <raymath.h>
typedef struct AssetsPack {
	Texture2D* padTexture;
	Texture2D* ballTexture;
	Sound* reboundSound;
}AssetsPack;

#define NUMBER_OF_IMAGES 8
#define NUMBER_OF_SOUNDS 4
extern const char* imageFilename[];
extern const char* soundFilename[];

void LoadSounds(Sound soundArray[], const char* soundFilename[]);
void LoadImages(Image imageArray[], const char* imageFilename[]);
void LoadTextures(Texture2D textureArray[], Image* imageArray);
void UnloadImages(Image* imageArray);
void UnloadTextures(Texture2D* textureArray);
void UnloadSounds(Sound* soundArray);
void ResizeForBall(Image* imagePtr, float ballRadius);