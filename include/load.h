#ifndef LOAD_H
#define LOAD_H

#include "raylib.h"

typedef struct{
  Texture2D *textures;
  int count;
  int capacity;
} LoadedTexture;

int InitLoadTexture(LoadedTexture *loadedTexture);
int AddTexture(LoadedTexture *loadedTexture, const char* texturepath);
void FreeTexture(LoadedTexture *loadedTexture);

#endif
