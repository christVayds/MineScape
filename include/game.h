#ifndef GAME_H
#define GAME_H

#include <raylib.h>

#define SCREENWIDTH 800
#define SCREENHEIGHT 500
#define MAXFPS 120

// BLOCKS
#define BLOCKSIZE 16
#define RECT_NONE (Rectangle){0, 16, BLOCKSIZE, BLOCKSIZE}
#define RECT_DIRT (Rectangle){0, 0, BLOCKSIZE, BLOCKSIZE}
#define RECT_ROCK (Rectangle){16, 0, BLOCKSIZE, BLOCKSIZE}
#define RECT_WATER (Rectangle){32, 0, BLOCKSIZE, BLOCKSIZE}
#define RECT_LAVA (Rectangle){48, 0, BLOCKSIZE, BLOCKSIZE}

// ENTITY
#define ENTITYWIDTH 16
#define ENTITYHEIGHT 32

// WORLD
#define WORLDWIDTH 500
#define WORLDHEIGHT 500
#define GRAVITY 800.0f

// INVENTORY
#define SLOTSIZE 40
#define SLOTPADDING 10
#define PLAYERINVENTORYREC (Vector2){((SLOTSIZE+SLOTPADDING)*5)+SLOTPADDING, ((SLOTSIZE+SLOTPADDING)*5)+SLOTPADDING}
#define PLAYERINVENTORYPOSITION (Vector2){(SCREENWIDTH - PLAYERINVENTORYREC.x) / 2, (SCREENHEIGHT - PLAYERINVENTORYREC.y) / 2}
#define FIVESLOTSIZE (Vector2){((SLOTSIZE+SLOTPADDING)*5)+SLOTPADDING, SLOTPADDING+SLOTPADDING+SLOTSIZE}
#define FIVESLOTPOSITION (Vector2){(SCREENWIDTH - FIVESLOTSIZE.x) / 2, (SCREENHEIGHT - FIVESLOTSIZE.y) - 10}
#define PLAYERINVENTORYSIZE 20
#define PLAYERTOPINVENTORY 5
#define SLOTMAXQUANTITY 69  // the maximun quantity you can place in every slot

// DEBUGGING 
#define DEBUGGING true

// KEY INPUT 
#define WALK_LEFT KEY_A 
#define WALK_RIGHT KEY_D
#define JUMP_UP KEY_SPACE
#define INVENTORY KEY_E 
#define NEXT_INV KEY_TAB
#define RESET_ZOOM KEY_Q

// COLORS 
#define COLOR_DEBUG (Color){0, 0, 0, 100}

typedef struct{
  char *name;
  int fps;
} Game;

typedef struct{
  Vector2 position;
  unsigned int Map[WORLDWIDTH * WORLDHEIGHT];
} Chunk;

typedef struct{
  Vector2 startpos;
  Vector2 endpos;
  Color color;
} RayLine;

void DrawDebugging(int show);
void UpdatePlayerCamera(Camera2D *camera, Vector2 *playerposition, float wheel);

void UpdateRayLine(RayLine *rayLine, Vector2 *startpos, Vector2 *endpos);
void DrawRayLine(RayLine *rayLine);

#endif
