#pragma once

#include <text.h>

#define N_NEIGHBOURS 8

#define WORLD_WIDTH (BUFFER_WIDTH_CHARS * 3)
#define WORLD_HEIGHT (BUFFER_HEIGHT_CHARS * 3)

#define SIMULATION_TICK 50

typedef enum : char {
  DEAD,
  ALIVE,
} Cell;

typedef Cell World[WORLD_WIDTH][WORLD_HEIGHT];

extern int simulation_cooldown_ms;

extern const Vec2 neighbour_vectors[N_NEIGHBOURS];

extern size_t generation, population, n_deaths, n_births;

void init_world(World world);
Result get_cell(const World world, const Vec2 v, Cell* cell);
Result set_cell(World world, const Vec2 v, const Cell cell);
size_t live_neighbours(const World world, const Vec2 cell);
void iterate(World world);
