#include "AssetsManager.h"
#include "GameLogic.h"
#include <stdio.h>

const char* imageFilename[] = {
    "LACOURSE2",
    "kebab",
    "inventory",
    "saucisson",
    "volant",
    "poule2",
    "title",
    "volant2",
    "settings-inverted",
    "settings",

};

const char* soundFilename[] = {
    "boom",
    "drift",
    "closing",
    "opening"
};

const char* shaderFilename[] = {
	"brick_outline",
    "blur"
};

AssetsRepository createAssetsRepository(float ballRadius, Vector2 screen, Vector2 paddleBox) {
	AssetsRepository repo;
	LoadSounds(&repo, soundFilename);
	LoadImages(&repo, imageFilename);
    SetWindowIcon(repo.images[6]);

    ImageResize(&repo.images[1], paddleBox.x, paddleBox.y);
    ImageResize(&repo.images[5], paddleBox.x, paddleBox.y);
    ImageRotate(&repo.images[2], 90);
    ImageResize(&repo.images[2], screen.x * 0.6, screen.y * 0.6);

    ResizeForBall(&repo.images[3], ballRadius);
    ResizeForBall(&repo.images[4], ballRadius);
    ResizeForBall(&repo.images[7], ballRadius);
    ImageResize(&repo.images[8], WIDTH / 16, WIDTH / 16);
    ImageResize(&repo.images[9], WIDTH / 16, WIDTH / 16);

    //ResizeForBall(&repo.images[7], ballRadius);

    LoadTextures(&repo, repo.images);
	LoadShaders(&repo, shaderFilename);
	return repo;
}

void LoadSounds(AssetsRepository* repo, const char* soundFilename[])
{
    for (size_t i = 0; i < NUMBER_OF_SOUNDS; i++)
    {
        char path[100];
        snprintf(path, sizeof(path), "assets/sounds/%s.mp3",soundFilename[i]);
        repo->sounds[i] =  LoadSound(path);
    }
}

void LoadImages(AssetsRepository* repo, const char* imageFilename[])
{
    for (size_t i = 0; i < NUMBER_OF_IMAGES; i++)
    {
        char path[100];
        snprintf(path, sizeof(path), "assets/images/%s.png", imageFilename[i]);
        repo->images[i] = LoadImage(path);
    }
}

void LoadShaders(AssetsRepository* repo, const char* shaderFilename[])
{
    for (size_t i = 0; i < NUMBER_OF_SHADERS; i++)
    {
        char path[100];
        snprintf(path, sizeof(path), "assets/shaders/%s.fs", shaderFilename[i]);
        repo->shaders[i] = LoadShader(0, path);
    }
}

void LoadTextures(AssetsRepository* repo, Image* imageArray) {
    for (size_t i = 0; i < NUMBER_OF_IMAGES; i++)
    {
        repo->textures[i] = LoadTextureFromImage(imageArray[i]);
    }
}


void UnloadImages(AssetsRepository* repo) {
    for (size_t i = 0; i < NUMBER_OF_IMAGES; i++)
    {
        UnloadImage(repo->images[i]);
    }
}

void UnloadShaders(AssetsRepository* repo) {
    for (size_t i = 0; i < NUMBER_OF_SHADERS; i++)
    {
        UnloadShader(repo->shaders[i]);
    }
}

void UnloadTextures(AssetsRepository* repo) {
    for (size_t i = 0; i < NUMBER_OF_IMAGES; i++)
    {
        UnloadTexture(repo->textures[i]);
    }
}
void UnloadSounds(AssetsRepository* repo) {
    for (size_t i = 0; i < NUMBER_OF_SOUNDS; i++)
    {
        UnloadSound(repo->sounds[i]);
    }
}

void UnloadAllAssets(AssetsRepository* repo) {
	UnloadImages(repo);
	UnloadTextures(repo);
	UnloadShaders(repo);
	UnloadSounds(repo);
}

void ResizeForBall(Image* imagePtr,float ballRadius) {
    ImageResize(imagePtr, imagePtr->width * ballRadius * 0.004, imagePtr->height * ballRadius * 0.004);
}




