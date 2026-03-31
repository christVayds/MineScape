#include <stdlib.h>
#include <stdio.h>
#include "block.h"

Block *InitBlocks(unsigned int *Map, const int size, Vector2 *playerPosition){
  Block *newBlocks = (Block*)malloc(sizeof(Block) * size);

  // loop in map
  Vector2 position = {0, 0};
  int countx = 0;
  for(int i=0;i<size;i++){
    // create new block
    Block block; 

    // for texporary texture 
    block.textureRec = RECT_NONE;
    block.isLiquid = 0;
    
    // check type of block
    switch(Map[i]){
      case 1:     // DIRT
        block.blockType = BLOCK_DIRT;
        block.life = 2;
        block.color = GREEN;
        block.textureRec = RECT_DIRT;
        break;
      case 2:     // ROCK 
        block.blockType = BLOCK_ROCK;
        block.life = 3;
        block.color = BROWN;
        block.textureRec = RECT_ROCK;
        break;
      case 3:     // WATER 
        block.blockType = BLOCK_WATER;
        block.life = 1;
        block.color = BLUE;
        block.textureRec = RECT_WATER;
        block.isLiquid = 1;
        break;
      case 4:     // LAVA
        block.blockType = BLOCK_LAVA;
        block.life = 1;
        block.color = RED;
        block.textureRec = RECT_LAVA;
        block.isLiquid = 1;
        break;
      case 10:    // PLAYER's POSITION
        playerPosition->x = position.x;
        playerPosition->y = position.y - ENTITYHEIGHT;
        block.blockType = BLOCK_SPACE;
        block.life = 0;
        block.color = GREEN;
        break;
      default:    // SPACE
        block.blockType = BLOCK_SPACE;
        block.life = 0;
        block.color = GREEN;
        break;
    }
    // set position 
    block.position = position;
    
    // append to blocks
    newBlocks[i] = block;

    // update blocks position 
    countx++;
    position.x += BLOCKSIZE;
    if(countx >= WORLDWIDTH){
      position.x = 0;
      position.y += BLOCKSIZE;
      countx = 0;
    }
  }

  return newBlocks;
}

void InteractBlocks(Vector2 playerPosition, RayLine rayLine, Blocks *blocks, Camera2D *camera){
  // get the player's rectangle
  Rectangle playerRec = (Rectangle){playerPosition.x, playerPosition.y, ENTITYWIDTH, ENTITYHEIGHT};
  // get the distance of player position and the mouse position (rayline startpos and endpos)
  float distance = GetDistance(rayLine.startpos, rayLine.endpos);

  WorldPoints points = BlocksVisibleInCamera(camera);

  for(int y=points.startY;y<points.endY;y++){
    for(int x=points.startX;x<points.endX;x++){
      int i = y * WORLDWIDTH + x;

      // get block's rectangle
      Rectangle blockRec = (Rectangle){blocks->blocks[i].position.x, blocks->blocks[i].position.y, BLOCKSIZE, BLOCKSIZE};
      // check if mouse collide in a block
      if(rayLine.endpos.x > blocks->blocks[i].position.x && 
        rayLine.endpos.x < blocks->blocks[i].position.x + BLOCKSIZE && 
        rayLine.endpos.y > blocks->blocks[i].position.y && 
        rayLine.endpos.y < blocks->blocks[i].position.y + BLOCKSIZE &&
        !CheckCollisionRecs(playerRec, blockRec) &&
        distance < 100.0f)
      {
        // if block type is not space - breeak block  
        if(blocks->blocks[i].blockType){
          blocks->blocks[i].life -= 1;
          if(blocks->blocks[i].life < 0) blocks->blocks[i].blockType = BLOCK_SPACE;
        } else {
          // if block type is space - place a block
          bool canPlaceBlock = false;

          // check the blocks around the space to be placed a block
          if(i > WORLDWIDTH && blocks->blocks[i-WORLDWIDTH].blockType) canPlaceBlock = true;                        // check top 
          else if(i < (blocks->size - WORLDWIDTH) && blocks->blocks[i+WORLDWIDTH].blockType) canPlaceBlock = true;  // check bottom
          else if(i > 1 && blocks->blocks[i-1].blockType) canPlaceBlock = true;                                     // check left
          else if((i % WORLDWIDTH) < WORLDWIDTH && blocks->blocks[i+1].blockType) canPlaceBlock = true;             // check right 
        
          if(canPlaceBlock){
            blocks->blocks[i].blockType = BLOCK_DIRT;
            blocks->blocks[i].life = 2;
            blocks->blocks[i].color = GREEN;
            blocks->blocks[i].textureRec = RECT_DIRT;
          }
        }
        break;
      }
    }
  } 
}

int blockNeighboreChecker(const int i, Blocks *blocks){
  int left = 0;
  int right = 0;
  int top = 0; 
  int down = 0;

  // check left 
  if(i > 1 && blocks->blocks[i-1].blockType && !blocks->blocks[i-1].isLiquid) left = 1;

  // check right 
  if((i % WORLDWIDTH) < WORLDWIDTH && i < blocks->size-1){ 
    if(blocks->blocks[i+1].blockType && !blocks->blocks[i+1].isLiquid)
      right = 1;
  }

  // check top 
  if(i > WORLDWIDTH && blocks->blocks[i-WORLDWIDTH].blockType && !blocks->blocks[i-WORLDWIDTH].isLiquid) top = 1;

  // check down 
  if(i < (blocks->size - WORLDWIDTH) && blocks->blocks[i+WORLDWIDTH].blockType && !blocks->blocks[i+WORLDWIDTH].isLiquid) down = 1;

  if(right && left && top && down) return 1;
  return 0;
}

void DrawBlocks(Blocks *blocks, Texture2D texture, Camera2D *camera){ 
  // get the startX, startY, endX and endY blocks from camera 
  WorldPoints points = BlocksVisibleInCamera(camera);
  
  for(int y = points.startY;y<points.endY;y++){
    for(int x = points.startX;x<points.endX;x++){
      // get the index
      int index = y * WORLDWIDTH + x;

      // draw the background
      DrawTextureRec(texture, (Rectangle){16,16,BLOCKSIZE,BLOCKSIZE}, blocks->blocks[index].position, WHITE); 
      // check if block is space
      if(blocks->blocks[index].blockType){ 
        // check for block neighbores
        if(!blockNeighboreChecker(index, blocks))
          DrawTextureRec(texture, blocks->blocks[index].textureRec, blocks->blocks[index].position, WHITE);
        else
          DrawTextureRec(texture, blocks->blocks[index].textureRec, blocks->blocks[index].position, BLACK);
      }
    }
  }
}

void FreeBlocks(Blocks *blocks){
  free(blocks->blocks);
}
