#include <SDL3/SDL_log.h>
#include <automata.h>
#include <geometry.h>
#include <stddef.h>
#include <util.h>

const Vec2 neighbour_vectors[N_NEIGHBOURS] = {
    {-1, -1},
    {0, -1},
    {1, -1},
    {-1, 0},
    {1, 0},
    {-1, 1},
    {0, 1},
    {1, 1},
};

int simulation_cooldown_ms = 0;

size_t generation = 0, population = 0, n_deaths = 0, n_births = 0;

size_t live_neighbours(const World world, const Vec2 cell) {
  static Cell neighbour = DEAD;
  size_t n_neighbours = 0;
  for (size_t i = 0; i < N_NEIGHBOURS; ++i) {
    const Vec2 v = Vec2_add(cell, neighbour_vectors[i]);
    if (get_cell(world, v, &neighbour) && neighbour)
      ++n_neighbours;
  }
  return n_neighbours;
}

Result get_cell(const World world, const Vec2 v, Cell* cell) {
  if (v.x < 0 || v.x >= WORLD_WIDTH || v.y < 0 || v.y >= WORLD_HEIGHT)
    return ERROR;
  *cell = world[v.x][v.y];
  return SUCCESS;
}

Result set_cell(World world, const Vec2 v, const Cell cell) {
  if (v.x < 0 || v.x >= WORLD_WIDTH || v.y < 0 || v.y >= WORLD_HEIGHT)
    return ERROR;

  const Cell current = world[v.x][v.y];
  if (current == cell)
    return ERROR;

  world[v.x][v.y] = cell;
  return SUCCESS;
}

void init_world(World world) {
  n_births = n_deaths = population = generation = 0;
  for (size_t y = 0; y < WORLD_HEIGHT; ++y)
    for (size_t x = 0; x < WORLD_WIDTH; ++x)
      world[x][y] = DEAD;
}

void iterate(World world) {
  static Vec2 to_kill[WORLD_WIDTH * WORLD_HEIGHT] = {}, to_birth[WORLD_WIDTH * WORLD_HEIGHT] = {};

  n_deaths = n_births = population = 0;
  for (size_t y = 0; y < WORLD_HEIGHT; ++y) {
    for (size_t x = 0; x < WORLD_WIDTH; ++x) {
      const Vec2 v = {x, y};
      const Cell cell = world[x][y];
      const size_t n_neighbours = live_neighbours(world, v);
      if (cell) ++population;
      if (cell && n_neighbours < 2 || n_neighbours > 3)
        to_kill[n_deaths++] = v;
      if (!cell && n_neighbours == 3)
        to_birth[n_births++] = v;
    }
  }

  for (size_t i = 0; i < n_deaths; ++i) {
    const Vec2 v = to_kill[i];
    world[v.x][v.y] = DEAD;
  }

  for (size_t i = 0; i < n_births; ++i) {
    const Vec2 v = to_birth[i];
    world[v.x][v.y] = ALIVE;
  }

  ++generation;
}
