#include <stdlib.h>
#include "block.h"
#include "minemath.h"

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
      position.x = 100;
      position.y += BLOCKSIZE;
      countx = 0;
    }
  }

  return newBlocks;
}

void InteractBlocks(Vector2 playerPosition, RayLine rayLine, Blocks *blocks){
  // get the player's rectangle
  Rectangle playerRec = (Rectangle){playerPosition.x, playerPosition.y, ENTITYWIDTH, ENTITYHEIGHT};
  // get the distance of player position and the mouse position (rayline startpos and endpos)
  float distance = GetDistance(rayLine.startpos, rayLine.endpos);
  for(int i=0;i<blocks->size;i++){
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
        if(i > WORLDWIDTH && blocks->blocks[i-WORLDWIDTH].blockType) canPlaceBlock = true;
        else if(i < (blocks->size - WORLDWIDTH) && blocks->blocks[i+WORLDWIDTH].blockType) canPlaceBlock = true;
        else if(i > 1 && blocks->blocks[i-1].blockType) canPlaceBlock = true;
        else if((i % WORLDWIDTH) < WORLDWIDTH && blocks->blocks[i+1].blockType) canPlaceBlock = true;
        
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

void DrawBlocks(Blocks *blocks, Texture2D texture){
  for(int i=0;i<blocks->size;i++){
    if(blocks->blocks[i].blockType){
      //DrawRectangle(blocks->blocks[i].position.x, blocks->blocks[i].position.y, BLOCKSIZE, BLOCKSIZE, blocks->blocks[i].color);
      DrawTextureRec(texture, blocks->blocks[i].textureRec, blocks->blocks[i].position, WHITE);
    }
  }
}

void FreeBlocks(Blocks *blocks){
  free(blocks->blocks);
}
