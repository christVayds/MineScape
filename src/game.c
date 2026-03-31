#include "game.h"
#include "minemath.h"

void UpdatePlayerCamera(Camera2D *camera, Vector2 *playerposition, float wheel){
  float smoothSpeed = 0.1f;
  float zoomSensitivity = 0.1f;
  camera->target.x += (int)((playerposition->x - camera->target.x) * smoothSpeed);
  camera->target.y += (int)((playerposition->y - camera->target.y) * smoothSpeed);
  camera->zoom += wheel * zoomSensitivity;
  if(camera->zoom < 0.1f) camera->zoom = 0.1f;
}

void UpdateRayLine(RayLine *rayLine, Vector2 *startpos, Vector2 *endpos){
  rayLine->startpos.x = startpos->x + (ENTITYWIDTH / 2);
  rayLine->startpos.y = startpos->y + (ENTITYHEIGHT / 2);
  rayLine->endpos.x   = endpos->x;
  rayLine->endpos.y   = endpos->y;
}

// debugging
void DrawRayLine(RayLine *rayLine){
  if(DEBUGGING){
    float distance = GetDistance(rayLine->startpos, rayLine->endpos);
    DrawLineV(rayLine->startpos, rayLine->endpos, rayLine->color);
    DrawText(TextFormat("Distance: %f", distance), rayLine->endpos.x, rayLine->endpos.y, 15.0f, WHITE);
  }
}

void DrawDebugging(int show){
  if(show && DEBUGGING){
    DrawRectangle(0, 0, 200, SCREENHEIGHT, COLOR_DEBUG);
    DrawFPS(10, 10);
  }
}
