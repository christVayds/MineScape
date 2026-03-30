#ifndef SCENE_H
#define SCENE_H

#include "entity.h"
#include "block.h"
#include "inventory.h"
#include "game.h"
#include "raylib.h"
#include "load.h"

typedef enum {
  SCENE_MAINMENU,
  SCENE_PAUSED,
  SCENE_GAMEPLAY
} SceneType;

typedef enum{
  INT_NONE,
  INT_INV
} InvInterface;

typedef struct{
  SceneType currentScene;   // active scene
  InvInterface invInterface;
  Entity *player;           // player 
  Blocks *blocks;           // blocks / world
  Camera2D *camera;         // camera 
  Inventory *inventory;     // player inventory
  RayLine *rayLine;         // rayline
  LoadedTexture *loadedTextures; // load texture
} GameScene;

void UpdateScene(const float dt, GameScene *scene);
void DrawScene(GameScene *scene);
void DrawSceneUI(GameScene *scene);
void UserInputScene(GameScene *scene);

#endif
