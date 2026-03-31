#include "scene.h"
#include "inventory.h"

void UpdateGamePlay(const float dt, GameScene *scene){
  float wheel = GetMouseWheelMove();
  Vector2 mousepos = GetMousePosition();
  Vector2 mouseToScreen = GetScreenToWorld2D(mousepos, *scene->camera);
  
  // UPDATE CANMEA
  UpdatePlayerCamera(scene->camera, &scene->player->position, wheel);
  
  // UPDATE PLAYER
  EntityUpdate(dt, scene->player, scene->blocks, scene->camera); 

  // UPDATE RAYLINE
  UpdateRayLine(scene->rayLine, &scene->player->position, &mouseToScreen);
}

// DRAW GAMEPLAY 
void DrawGamePlay(GameScene *scene){ 
  // DRAW BLOCKS
  DrawBlocks(scene->blocks, scene->loadedTextures->textures[0], scene->camera); 

  // DRAW PLAYER
  EntityDraw(scene->player);

  // DRAW RAYLINE 
  DrawRayLine(scene->rayLine);
}

// DRAW GAMEPLAY UI
void DrawGamePlayUI(GameScene *scene){
  DrawInventory(scene->inventory);

  switch(scene->invInterface){
    default:
      scene->invInterface = INT_NONE;
      break;
    case INT_NONE:
      DrawFiveSlot(scene->inventory);
      break;
    case INT_INV:
      DrawInventory(scene->inventory);
      break;
  }
}

// GAMEPLAY USER INPUT
void UserInputGamePlay(GameScene *scene){
  switch(scene->invInterface){
    default:
      scene->invInterface = INT_NONE;
      break;

    case INT_NONE: // PLAYING
      
      // MOUSE CLICK (LEFT CLICK) 
      if(IsMouseButtonPressed(0)){
        switch(GetActiveItemType(scene->inventory)){
          default: // NOTE: Temporary
            InteractBlocks(scene->player->position, *scene->rayLine, scene->blocks, scene->camera);
            break;
          case ITEM_BLOCK:
            InteractBlocks(scene->player->position, *scene->rayLine, scene->blocks, scene->camera);
            break;
          case ITEM_WEAPON:
            break;
          case ITEM_FOOD:
            break;
          case ITEM_TOOLS:
            break;
        } 
      }
      
      // Press E to open inventory
      if(IsKeyPressed(INVENTORY)){
        scene->inventory->show = true; 
        scene->invInterface = INT_INV;
        ReadyInventory(scene->inventory, PLAYERINVENTORYPOSITION, scene->inventory->size);
      } else if(IsKeyPressed(NEXT_INV)){
        scene->inventory->activeSlot++;
        if(scene->inventory->activeSlot >= 5) scene->inventory->activeSlot = 0;
      } else if(IsKeyPressed(RESET_ZOOM)){
        scene->camera->zoom = 1.0f;
      }
      break;

    case INT_INV: // OPEN INVENTORY 
        // press E to close inventory
        if(IsKeyPressed(KEY_E)){
          scene->inventory->show = false; 
          scene->invInterface = INT_NONE;
          ReadyInventory(scene->inventory, FIVESLOTPOSITION, 5);
        }
      break;
  } 
}

// GAMEPLAY INPUT
void UserInputScene(GameScene *scene){
  switch(scene->currentScene){
    case SCENE_MAINMENU:              // MAIN MENU 
      break;
    case SCENE_PAUSED:                // PAUSED MENU 
      break;
    case SCENE_GAMEPLAY:              // GAME PLAY
      UserInputGamePlay(scene);
      break;
  } 
}

void UpdateScene(const float dt, GameScene *scene){
  switch(scene->currentScene){
    case SCENE_MAINMENU:              // MAIN MENU 
      break;
    case SCENE_PAUSED:                // PAUSED MENU 
      break;
    case SCENE_GAMEPLAY:              // GAME PLAY
      UpdateGamePlay(dt, scene);
      break;
    default:
      // return to main menu
      scene->currentScene = SCENE_MAINMENU;
  }
}

void DrawScene(GameScene *scene){
  switch(scene->currentScene){
    case SCENE_MAINMENU:
      break;
    case SCENE_PAUSED:
      break;
    case SCENE_GAMEPLAY:
      DrawGamePlay(scene); 
      break;
    default:
      // return to main menu
      scene->currentScene = SCENE_MAINMENU;
  }
}

void DrawSceneUI(GameScene *scene){
  switch(scene->currentScene){
    case SCENE_MAINMENU:
      break;
    case SCENE_PAUSED:
      break;
    case SCENE_GAMEPLAY:
      DrawGamePlayUI(scene); 
      break;
    default:
      // return to main menu
      scene->currentScene = SCENE_MAINMENU;
  }
}
