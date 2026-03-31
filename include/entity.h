#ifndef ENTITY_H
#define ENTITY_H

#include <raylib.h>
#include "block.h"

typedef struct {
  Vector2 position;
  float speed;
  Vector2 velocity;
  float acceleration;
  float maxSpeed;
  float friction;
  bool isGround;
  float jumpForce;
} Entity;

void EntityUpdate(const float dt, Entity *entity, Blocks *blocks, Camera2D *camera);
void EntityDraw(Entity *entity);

#endif
