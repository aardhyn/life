#pragma once

#include <text.h>

#define N_NEIGHBOURS 8
#define N_GLIDER_CELLS 5

#define WORLD_WIDTH (BUFFER_WIDTH_CHARS)
#define WORLD_HEIGHT (BUFFER_HEIGHT_CHARS * 2)

typedef enum : char {
  DEAD,
  ALIVE,
} Cell;

typedef Cell World[WORLD_WIDTH][WORLD_HEIGHT];

extern const Vec2 neighbour_vectors[N_NEIGHBOURS];
extern const Vec2 glider_vectors[N_GLIDER_CELLS];

void init_world(World world);
size_t live_neighbours(const World world, const Vec2 cell);
void iterate(World world);
