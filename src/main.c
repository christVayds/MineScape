#include <stdio.h>
#include <stdlib.h>
#include <raylib.h>

#include "game.h"
#include "entity.h"
#include "scene.h"
#include "block.h"
#include "inventory.h"
#include "load.h"

int main(){
  
  // INITIALIZE GAME
  Game game = {
    "MineScape",      // name of the game 
    60                // fps
  };

  // INITIALIZE WINDOW
  InitWindow(SCREENWIDTH, SCREENHEIGHT, game.name);

  // LOAD TEXTURES
  LoadedTexture loadedTextures;
  InitLoadTexture(&loadedTextures);
  if(!AddTexture(&loadedTextures, "assets/tiles/minescapetiles.png")) printf("Invalid file\n");
  else printf("Loaded successfull\n");

  // MAP matrix
  unsigned int Map[WORLDWIDTH * WORLDHEIGHT] = {
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,10,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,3,3,3,3,3,3,3,3,3,1,4,1,1,1,1,1,
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
  };
 
  // CAMERA 
  Camera2D camera       = {0};
  camera.target         = (Vector2){SCREENWIDTH/2.0f, SCREENHEIGHT/2.0f};
  camera.offset         = (Vector2){SCREENWIDTH/2.0f, SCREENHEIGHT/2.0f};
  camera.rotation       = 0.0f;
  camera.zoom           = 1.0f;

  // PLAYER 
  Entity player        = {0};
  player.position      = (Vector2){0, 0};
  player.speed         = 150.0f;
  player.velocity      = (Vector2){0., 0};
  player.acceleration  = 600.0f;
  player.maxSpeed      = 300.0f;
  player.friction      = 800.0f;
  player.isGround      = false;
  player.jumpForce     = -400.0f;

  RayLine rayLine;
  rayLine.color        = WHITE;

  // BLOCKS
  Blocks blocks;
  blocks.size         = WORLDWIDTH * WORLDHEIGHT;
  blocks.blocks       = InitBlocks(Map, blocks.size, &player.position);     // blocks created

  // SHOW / HIDE Debugging
  int showDebugging   = 0;

  // INVENTORY
  Inventory inventory;
  if(!InitInventory(&inventory, PLAYERINVENTORYSIZE)){
    // memory allocation failed, end the game
    printf("Inventory Memory Allocation Fails\n");
    return -1;
  }

  // SCENE
  GameScene scene;
  scene.currentScene    = SCENE_GAMEPLAY;
  scene.invInterface    = INT_NONE;
  scene.player          = &player;          // player 
  scene.camera          = &camera;          // camera 
  scene.blocks          = &blocks;          // blocks 
  scene.inventory       = &inventory;       // player inventory 
  scene.rayLine         = &rayLine;         // ray line
  scene.loadedTextures  = &loadedTextures;  // load texture

  SetTargetFPS(game.fps);
  while(!WindowShouldClose()){
    // UPDATE 
    const float dt = GetFrameTime();
    
    // UPDATE SCENE 
    UpdateScene(dt, &scene);

    // INPUT LOCAL SCENE 
    UserInputScene(&scene);

    // INPUT (GLOBAL)
    if(IsKeyPressed(KEY_L)) showDebugging = !showDebugging; 
    
    // DRAW 
    BeginDrawing();
      // clear backgound
      ClearBackground(BLACK);
      BeginMode2D(camera);
        
        // DRAW INSIDE CAMERA
        DrawScene(&scene);

      EndMode2D();
      
      // DRAW SCENE UI 
      DrawSceneUI(&scene);
      
      // DRAW OUTSIDE CAMERA  
      DrawDebugging(showDebugging);   // DEBUG
    EndDrawing();
  }
  
  // free memory allocations
  FreeTexture(&loadedTextures);       // unload textures
  FreeBlocks(&blocks);
  FreeInventory(&inventory);          // free inventory
  CloseWindow();
  return 0;
}
