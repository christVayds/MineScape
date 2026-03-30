#ifndef MINEMATH_H
#define MINEMATH_H

#include "raylib.h"

typedef struct{
  float x;
  float y;
} vec2;

float GetDistance(Vector2 obj1, Vector2 obj2);
Vector2 Vec2Add(Vector2 obj1, Vector2 obj2);

#endif
