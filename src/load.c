#include "load.h"
#include <stdlib.h>

int InitLoadTexture(LoadedTexture *loadedTexture){
  loadedTexture->count = 0;
  loadedTexture->capacity = 8;
  loadedTexture->textures = (Texture2D*)malloc(sizeof(Texture2D) * loadedTexture->capacity);
  if(!loadedTexture->textures) return -1;
  return 1;
}

int AddTexture(LoadedTexture *loadedTexture, const char* texturepath){ 
  if(FileExists(texturepath)){ 
    if(loadedTexture->count > loadedTexture->capacity){
      loadedTexture->capacity += 8;
      loadedTexture->textures = realloc(loadedTexture->textures, sizeof(loadedTexture->capacity));
    }

    loadedTexture->textures[loadedTexture->count++] = LoadTexture(texturepath);
    return 1;
  } 
  else return 0;
}

void FreeTexture(LoadedTexture *loadedTexture){

  // unload all textures 
  for(int i=0;i<loadedTexture->count;i++){
    UnloadTexture(loadedTexture->textures[i]);
  }

  // free texture array
  free(loadedTexture->textures);
}

