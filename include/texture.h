#ifndef LOAD_H
#define LOAD_H

// NOTE: define texture rectangle here

#include <raylib.h>
#include "game.h"

// BLOCKS RECTANGLE
#define DIRT_REC (Rectangle){0, 0, BLOCKWIDTH, BLOCKHEIGHT}
#define ROCK_REC (Rectangle){64, 0, BLOCKWIDTH, BLOCKHEIGHT}
#define WATER_REC (Rectangle){128, 0, BLOCKWIDTH, BLOCKHEIGHT}
#define LAVA_REC (Rectangle){192, 0, BLOCKWIDTH, BLOCKHEIGHT}

#endif
