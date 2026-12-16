#pragma once

#include <text.h>

#define N_NEIGHBOURS 8

#define WORLD_WIDTH (BUFFER_WIDTH_CHARS)
#define WORLD_HEIGHT (BUFFER_HEIGHT_CHARS)

#define SIMULATION_TICK 50

typedef enum : char {
  DEAD,
  ALIVE,
} Cell;

typedef Cell World[WORLD_WIDTH][WORLD_HEIGHT];

extern int simulation_cooldown_ms;

extern const Vec2 neighbour_vectors[N_NEIGHBOURS];

void init_world(World world);
size_t live_neighbours(const World world, const Vec2 cell);
void iterate(World world);
