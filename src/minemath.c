#include "minemath.h"
#include "game.h"
#include <math.h>

float GetDistance(Vector2 obj1, Vector2 obj2){
  float dx = obj2.x - obj1.x;
  float dy = obj2.y - obj1.y;
  float distance = sqrt((dx * dx) + (dy * dy));

  return distance;
}

Vector2 Vec2Add(Vector2 obj1, Vector2 obj2){
  return (Vector2){.x = obj1.x + obj2.x, .y=obj1.y + obj2.y};
}

float lerp(float a, float b, float t){
  return a + t * (b - a);
}

// return the x1, xN, y1, yN blocks that visible to player's camera 
WorldPoints BlocksVisibleInCamera(Camera2D *camera){
  float camLeft = camera->target.x - (SCREENWIDTH / 2.0f) / camera->zoom;
  float camTop  = camera->target.y - (SCREENHEIGHT / 2.0f) / camera->zoom;
  float camRight  = camera->target.x + (SCREENWIDTH / 2.0f) / camera->zoom;
  float camBottom = camera->target.y + (SCREENHEIGHT / 2.0f) / camera->zoom;
  
  int startX = (int)(camLeft / BLOCKSIZE) - 1;
  int startY = (int)(camTop / BLOCKSIZE) - 1;
  int endX = (int)(camRight / BLOCKSIZE) + 1;
  int endY = (int)(camBottom / BLOCKSIZE) + 1;

  // clamp
  if(startX < 0) startX = 0;
  if(startY < 0) startY = 0;
  if(endX > WORLDWIDTH) endX = WORLDWIDTH;
  if(endY > WORLDHEIGHT) endY = WORLDHEIGHT;

  return (WorldPoints){startX, startY, endX, endY};
}
