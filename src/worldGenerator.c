#include "worldGenerator.h"
#include "minemath.h"
#include "game.h"
#include <math.h>


// hash function
float random2(int x, int y) {
  int n = x + y * 57; 
  n = (n << 13) ^ n;
  return (1.0 - ((n * (n * n * 15731 + 789221) + 1376312589) & 0x7fffffff) / 1073741824.0);
}

float smooth(float t){
  return t * t * (3 - 2 * t);
}

// 2D noise
float noise2D(float x, float y) {
  int x0 = (int)x;
  int y0 = (int)y;

  float xf = x - x0;
  float yf = y - y0;

  float v1 = random2(x0, y0);
  float v2 = random2(x0 + 1, y0);
  float v3 = random2(x0, y0 + 1);
  float v4 = random2(x0 + 1, y0 + 1);

  float i1 = lerp(v1, v2, smooth(xf));
  float i2 = lerp(v3, v4, smooth(xf));

  return lerp(i1, i2, smooth(yf));
}

// scale = zoom level
void GenerateWorld(unsigned int *map, const float scale, const float threshold, int seedx, int seedy){
  for(int y=0;y<WORLDHEIGHT;y++){
    for(int x=0;x<WORLDWIDTH;x++){
      float n = noise2D(x * scale * seedx, y * scale * seedy) + scale * noise2D(x * 0.01f, y * 0.01f);
      if(n > threshold){
        map[x + y * WORLDWIDTH] = 2;
      } else {
        map[x + y * WORLDWIDTH] = 0; // empty
      }
    }
  }
}

// make start position for the player
void GenerateStartPosition(unsigned int *map){
  const int width = 10;
  const int height = 10;
  int startX = WORLDWIDTH / 2.0f;
  int startY = WORLDHEIGHT / 2.0f;
  int endX = startX + width;
  int endY = startY + height;
 
  // temporary
  unsigned int copymap[100] = {
    0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,10,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,
    1,1,1,1,1,1,1,1,1,1,
  };
  int worldIndex = 0;

  for(int y=startY;y<endY;y++){
    for(int x=startX;x<endX;x++){
      int index = y * WORLDWIDTH + x;
      map[index] = copymap[worldIndex];

      worldIndex++;
    }
  }
}

int countNeighbors(unsigned int *map, int x, int y){
  int count = 0;

  for (int dy = -1; dy <= 1; dy++) {
    for (int dx = -1; dx <= 1; dx++) {
      if (dx == 0 && dy == 0) continue;
      int nx = x + dx;
      int ny = y + dy;
      if (nx < 0 || ny < 0 || nx >= WORLDWIDTH || ny >= WORLDHEIGHT)
        count++;
      else if (map[nx + ny * WORLDWIDTH] == 1)
        count++;
    }
  }
  return count;
}

void smoothMap(unsigned int *map){
  int newMap[WORLDWIDTH * WORLDHEIGHT];

  for (int y = 0; y < WORLDHEIGHT; y++) {
    for (int x = 0; x < WORLDWIDTH; x++) {
      int neighbors = countNeighbors(map, x, y);

      if (neighbors > 4)
        newMap[x + y * WORLDWIDTH] = 1;
      else if (neighbors < 4)
        newMap[x + y * WORLDWIDTH] = 0;
      else
        newMap[x + y * WORLDWIDTH] = map[x + y * WORLDWIDTH];
      }
  }

  // copy back
  for (int y = 0; y < WORLDHEIGHT; y++)
    for (int x = 0; x < WORLDWIDTH; x++)
      map[x + y * WORLDWIDTH] = newMap[x + y * WORLDWIDTH];
}
