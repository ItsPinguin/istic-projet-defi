#include "AssetsManager.h"
#include <stdio.h>



const char* imageFilename[] = {
    
    "LACOURSE2",
    "kebab",
    "inventory",
    "saucisson",
    "volant2",
    "poule2",
    "title",
    "volant",
    "settings",

};

const char* soundFilename[] = {
    "boom",
    "drift",
    "closing",
    "opening"
};


void LoadSounds(Sound soundArray[], const char* soundFilename[])
{
    for (size_t i = 0; i < NUMBER_OF_SOUNDS; i++)
    {
        char path[100];
        snprintf(path, sizeof(path), "assets/sounds/%s.mp3",soundFilename[i]);
        soundArray[i] =  LoadSound(path);
    }
}

void LoadImages(Image imageArray[], const char* imageFilename[])
{
    for (size_t i = 0; i < NUMBER_OF_IMAGES; i++)
    {
        char path[100];
        snprintf(path, sizeof(path), "assets/images/%s.png", imageFilename[i]);
        imageArray[i] = LoadImage(path);
    }
}
void LoadTextures(Texture2D textureArray[],Image* imageArray) {
    for (size_t i = 0; i < NUMBER_OF_IMAGES; i++)
    {
        textureArray[i] = LoadTextureFromImage(imageArray[i]);
    }
}


void UnloadImages(Image* imageArray) {
    for (size_t i = 0; i < NUMBER_OF_IMAGES; i++)
    {
        UnloadImage(imageArray[i]);
    }
}
void UnloadTextures(Texture2D* textureArray) {
    for (size_t i = 0; i < NUMBER_OF_IMAGES; i++)
    {
        UnloadTexture(textureArray[i]);
    }
}
void UnloadSounds(Sound* soundArray) {
    for (size_t i = 0; i < NUMBER_OF_SOUNDS; i++)
    {
        UnloadSound(soundArray[i]);
    }
}
void ResizeForBall(Image* imagePtr,float ballRadius) {
    ImageResize(imagePtr, imagePtr->width * ballRadius * 0.004, imagePtr->height * ballRadius * 0.004);
}




