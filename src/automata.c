#include <SDL3/SDL_log.h>
#include <automata.h>
#include <stddef.h>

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

const Vec2 glider_vectors[N_GLIDER_CELLS] = {
    {1, 0},
    {2, 1},
    {0, 2},
    {1, 2},
    {2, 2},
};

size_t live_neighbours(const World world, const Vec2 cell) {
  size_t n_neighbours = 0;
  for (size_t i = 0; i < N_NEIGHBOURS; ++i) {
    const Vec2 v = add_vec2(cell, neighbour_vectors[i]);
    if (v.x < 0 || v.x >= WORLD_WIDTH || v.y < 0 || v.y >= WORLD_HEIGHT)
      continue;
    if (world[v.x][v.y])
      ++n_neighbours;
  }
  return n_neighbours;
}

void init_world(World world) {
  for (size_t y = 0; y < WORLD_HEIGHT; ++y)
    for (size_t x = 0; x < WORLD_WIDTH; ++x)
      world[x][y] = DEAD;

  for (size_t i = 0; i < N_GLIDER_CELLS; ++i) {
    const Vec2 v = glider_vectors[i];
    world[v.x][v.y] = ALIVE;
  }
}

void iterate(World world) {
  static size_t generation = 0;
  static Vec2 to_kill[WORLD_WIDTH * WORLD_HEIGHT] = {}, to_revive[WORLD_WIDTH * WORLD_HEIGHT] = {};

  size_t n_deaths = 0, n_revives = 0;
  for (size_t y = 0; y < WORLD_HEIGHT; ++y) {
    for (size_t x = 0; x < WORLD_WIDTH; ++x) {
      const Vec2 v = {x, y};
      const Cell cell = world[x][y];
      const size_t n_neighbours = live_neighbours(world, v);
      if (cell && n_neighbours < 2 || n_neighbours > 3)
        to_kill[n_deaths++] = v;
      if (!cell && n_neighbours == 3)
        to_revive[n_revives++] = v;
    }
  }

  for (size_t i = 0; i < n_deaths; ++i) {
    const Vec2 v = to_kill[i];
    world[v.x][v.y] = DEAD;
  }

  for (size_t i = 0; i < n_revives; ++i) {
    const Vec2 v = to_revive[i];
    world[v.x][v.y] = ALIVE;
  }

  SDL_Log("Generation %-10lu %lu %s, %llu revives", ++generation, n_deaths, n_deaths == 1 ? "death" : "deaths", n_revives);
}
