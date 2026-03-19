#include <stdio.h>
#include "raylib.h"

#define SCREENWIDTH 800
#define SCREENHEIGHT 500
#define MAXFPS 60

int main(){
  InitWindow(SCREENWIDTH, SCREENHEIGHT, "Paper Card");

  SetTargetFPS(MAXFPS);
  while(!WindowShouldClose()){
    // UPDATE  
    
    // INPUT 
    
    // DRAW 
    BeginDrawing();
      ClearBackground(WHITE);
    EndDrawing();
  }

  CloseWindow();
  return 0;
}
