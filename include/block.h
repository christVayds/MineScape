#ifndef BLOCK_H
#define BLOCK_H

#include "minemath.h"
#include "raylib.h"
#include "game.h"

typedef enum{
  BLOCK_SPACE,
  BLOCK_ROCK,
  BLOCK_DIRT,
  BLOCK_WATER,
  BLOCK_LAVA
} BlockType;

typedef struct{
  BlockType blockType;
  Rectangle textureRec;
  int life;
  Vector2 position;
  int isLiquid;
  Color color;
} Block;

typedef struct{
  Block *blocks;
  int size;
} Blocks;

Block *InitBlocks(unsigned int *Map, const int size, Vector2 *playerPosition);
void InteractBlocks(Vector2 playerPosition, RayLine rayLine, Blocks *blocks, Camera2D *camera);
void UpdateBlocks(const float dt, Blocks *blocks);
void DrawBlocks(Blocks *blocks, Texture2D texture, Camera2D *camera);
void FreeBlocks(Blocks *blocks);

#endif
