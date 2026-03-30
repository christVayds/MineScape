#include "minemath.h"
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
