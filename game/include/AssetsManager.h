#pragma once

#include <raylib.h>
#include <raymath.h>

#define NUMBER_OF_IMAGES 6
#define NUMBER_OF_SOUNDS 4
#define NUMBER_OF_SHADERS 2

typedef struct AssetsRepository {
	Image images[NUMBER_OF_IMAGES];
	Texture2D textures[NUMBER_OF_IMAGES];
	Sound sounds[NUMBER_OF_SOUNDS];
	Shader shaders[NUMBER_OF_SHADERS];

} AssetsRepository;



AssetsRepository createAssetsRepository(float ballRadius, Vector2 screen, Vector2 paddleBox);

typedef struct AssetsPack {
	Texture2D* padTexture;
	Texture2D* ballTexture;
	Sound* reboundSound;
}AssetsPack;

#define NUMBER_OF_IMAGES 9
#define NUMBER_OF_SOUNDS 4
extern const char* imageFilename[];
extern const char* soundFilename[];
extern const char* shaderFilename[];

void LoadSounds(AssetsRepository* repo, const char* soundFilename[]);
void LoadImages(AssetsRepository* repo, const char* imageFilename[]);
void LoadShaders(AssetsRepository* repo, const char* shaderFilename[]);
void LoadTextures(AssetsRepository* repo, Image* imageArray);
void UnloadImages(AssetsRepository* repo);
void UnloadTextures(AssetsRepository* repo);
void UnloadShaders(AssetsRepository* repo);
void UnloadSounds(AssetsRepository* repo);
void UnloadAllAssets(AssetsRepository* repo);
void ResizeForBall(Image* imagePtr, float ballRadius);