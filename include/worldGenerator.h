#ifndef WORLDGEN_H
#define WORLDGEN_H

// hash function
float random2(int x, int y);

// smooth step 
float smooth(float t);

float noise2D(float x, float y);

// generate cave 
void GenerateWorld(unsigned int *map, const float scale, const float threshold, int seedx, int seedy);
void GenerateStartPosition(unsigned int *map);
int countNeighbors(unsigned int *map, int x, int y);
void smoothMap(unsigned int *map);

#endif
