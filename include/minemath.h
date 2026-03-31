#ifndef MINEMATH_H
#define MINEMATH_H

#include "raylib.h"

typedef struct{
  float x;
  float y;
} vec2;

typedef struct{
  int startX, startY, endX, endY;
} WorldPoints;

float GetDistance(Vector2 obj1, Vector2 obj2);
Vector2 Vec2Add(Vector2 obj1, Vector2 obj2);
float lerp(float a, float b, float t);
WorldPoints BlocksVisibleInCamera(Camera2D *camera);

#endif
