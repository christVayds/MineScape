#include <stdio.h>

#include "entity.h"
#include "game.h"

void EntityUpdate(const float dt, Entity *entity, Blocks *blocks){
  Vector2 move = {0};
  if(IsKeyDown(WALK_RIGHT)) move.x = 1;
  if(IsKeyDown(WALK_LEFT)) move.x = -1; 

  // JUMP
  if(IsKeyPressed(JUMP_UP) && entity->isGround){
    entity->velocity.y = entity->jumpForce;
    entity->isGround = false;
  } 

  // update velocity
  entity->velocity.x += (entity->acceleration * dt) * move.x;   // X direction
  entity->velocity.y += GRAVITY * dt;                           // Y direction 

  // apply friction when no key pressed
  if(!IsKeyDown(WALK_RIGHT) && !IsKeyDown(WALK_LEFT)){
    if(entity->velocity.x > 0){
      entity->velocity.x -= entity->friction * dt;
      if(entity->velocity.x < 0) entity->velocity.x = 0;
    } else if(entity->velocity.x < 0){
      entity->velocity.x += entity->friction * dt;
      if(entity->velocity.x > 0) entity->velocity.x = 0;
    }
  }

  // clamp speed 
  if(entity->velocity.x > entity->maxSpeed) entity->velocity.x = entity->maxSpeed;
  if(entity->velocity.x < -entity->maxSpeed) entity->velocity.x = -entity->maxSpeed;

  // update player's x position
  Rectangle playerRec = {entity->position.x, entity->position.y, ENTITYWIDTH, ENTITYHEIGHT};
  playerRec.x += entity->velocity.x * dt;   // apply velocity
 
  // take the block where player collide to snap the player position
  Block *blockX = NULL;
  Block *blockY = NULL;

  // check collision in x collision 
  for(int i=0;i<blocks->size;i++){
    Rectangle blockRec = {blocks->blocks[i].position.x, blocks->blocks[i].position.y, BLOCKSIZE, BLOCKSIZE};
    if(CheckCollisionRecs(playerRec, blockRec) && blocks->blocks[i].blockType && !blocks->blocks[i].isLiquid){
      blockX = &blocks->blocks[i];
      break;
    } 
  }

  // apply player's x position 
  if(!blockX){
    entity->position.x = playerRec.x;
  } else {
    // snap player position 
    if(entity->velocity.x > 0)
      entity->position.x = blockX->position.x - ENTITYWIDTH;
    else if(entity->velocity.x < 0)
      entity->position.x = blockX->position.x + BLOCKSIZE;
    entity->velocity.x = 0;
  }

  // update player's y position 
  playerRec.x = entity->position.x;
  playerRec.y = entity->position.y + entity->velocity.y * dt;

  // check collision in y collision 
  for(int i=0;i<blocks->size;i++){
    Rectangle blockRec = {blocks->blocks[i].position.x, blocks->blocks[i].position.y, BLOCKSIZE, BLOCKSIZE};
    if(CheckCollisionRecs(playerRec, blockRec) && blocks->blocks[i].blockType && !blocks->blocks[i].isLiquid){
      blockY = &blocks->blocks[i];
      break;
    }
  }

  // upply player's y position 
  entity->isGround = false;
  if(!blockY){
    entity->position.y = playerRec.y;
  } else {
    // snap player position
    if(entity->velocity.y > 0){
      entity->position.y = blockY->position.y - ENTITYHEIGHT;
      entity->isGround = true;
    } else if(entity->velocity.y < 0){
      entity->position.y = blockY->position.y + BLOCKSIZE;
    }
    entity->velocity.y = 0;
  }
}

void EntityDraw(Entity *entity){
  DrawRectangle((int)entity->position.x, (int)entity->position.y, ENTITYWIDTH, ENTITYHEIGHT, RED);
}
