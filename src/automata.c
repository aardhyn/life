#include <assert.h>
#include <automata.h>
#include <geometry.h>
#include <stddef.h>
#include <stdlib.h>
#include <util.h>

const Vec2 Chunk_aa = {0, 0};
const Vec2 Chunk_bb = {CHUNK_WIDTH, CHUNK_HEIGHT};

const Vec2 neighbour_vectors[N_NEIGHBOURS] = {
    {0, -1},
    {1, -1},
    {-1, 0},
    {1, 0},
    {-1, 1},
    {0, 1},
    {1, 1},
    {-1, -1},
};

const Vec2 chunk_neighbour_deltas[CHUNK_N_NEIGHBOURS] = {
    {0, -(CHUNK_HEIGHT)},
    {CHUNK_WIDTH, -(CHUNK_HEIGHT)},
    {CHUNK_WIDTH, 0},
    {CHUNK_WIDTH, CHUNK_HEIGHT},
    {0, CHUNK_HEIGHT},
    {-(CHUNK_WIDTH), CHUNK_HEIGHT},
    {-(CHUNK_WIDTH), 0},
    {-(CHUNK_WIDTH), -(CHUNK_HEIGHT)},
};

size_t Chunk_live_neighbour_count(World* world, Chunk* chunk, const Vec2 cell) {
  Cell neighbour_c = DEAD;
  size_t n_neighbours = 0;
  int neighbour_chunk_id = -1;
  for (size_t i = 0; i < N_NEIGHBOURS; ++i) {
    const Vec2 neighbour_v = Vec2_add(cell, neighbour_vectors[i]);

    if (Chunk_cell_get(chunk, neighbour_v, &neighbour_c)) {
      if (neighbour_c) ++n_neighbours;
      continue;
    }

    CompassPoint neighbour_d;
    get_compass_direction(Chunk_aa, Chunk_bb, neighbour_v, &neighbour_d);

    if ((neighbour_chunk_id = chunk->neighbour_ids[neighbour_d]) == -1) {
      Cell neighbour_neighbour_c = DEAD;
      size_t neighbour_n_neighbours = 0;
      for (size_t i = 0; i < N_NEIGHBOURS; ++i) {
        const Vec2 neighbour_neighbour_v = Vec2_add(neighbour_v, neighbour_vectors[i]);
        const Vec2 neighbour_neighbour_world_v = Vec2_add(chunk->aa, neighbour_neighbour_v);
        if (World_cell_get(world, neighbour_neighbour_world_v, &neighbour_neighbour_c) && neighbour_neighbour_c)
          ++neighbour_n_neighbours;
      }

      if (neighbour_n_neighbours == 3) {
        const Vec2 neighbour_world_v = Vec2_add(chunk->aa, neighbour_v);
        World_new_chunk(world, neighbour_world_v);
      }

      continue;
    }

    const Vec2 neighbour_chunk_cell_v = {(neighbour_v.x + CHUNK_WIDTH) % CHUNK_WIDTH, (neighbour_v.y + CHUNK_HEIGHT) % CHUNK_HEIGHT};
    if (Chunk_cell_get(&world->chunks[neighbour_chunk_id], neighbour_chunk_cell_v, &neighbour_c) && neighbour_c)
      ++n_neighbours;
  }

  return n_neighbours;
}

Result World_cell_get(World* world, const Vec2 v, Cell* cell) {
  Chunk* chunk = nullptr;
  if (!World_chunk_find(world, v, &chunk) || !chunk)
    return ERROR;

  const Vec2 chunk_cell_v = Vec2_sub(v, chunk->aa);
  if (!Chunk_cell_get(chunk, chunk_cell_v, cell))
    return ERROR;

  return SUCCESS;
}

Result Chunk_cell_get(const Chunk* chunk, const Vec2 v, Cell* cell) {
  if (v.x < 0 || v.x >= CHUNK_WIDTH || v.y < 0 || v.y >= CHUNK_HEIGHT)
    return ERROR;

  *cell = chunk->cells[v.x][v.y];
  return SUCCESS;
}

Result Chunk_cell_set(Chunk* chunk, const Vec2 v, const Cell cell) {
  if (v.x < 0 || v.x >= CHUNK_WIDTH || v.y < 0 || v.y >= CHUNK_HEIGHT)
    return ERROR;

  const Cell current = chunk->cells[v.x][v.y];
  if (current == cell)
    return ERROR;

  chunk->cells[v.x][v.y] = cell;
  return SUCCESS;
}

Result World_new_chunk(World* world, Vec2 v) {
  const size_t new_chunk_id = world->n_chunks++;
  if (new_chunk_id >= MAX_CHUNKS)
    return ERROR;

  Vec2 chunk_position = {SDL_floor((float)v.x / CHUNK_WIDTH) * CHUNK_WIDTH, SDL_floor((float)v.y / CHUNK_HEIGHT) * CHUNK_HEIGHT};
  const Vec2 bb = {.x = chunk_position.x + CHUNK_WIDTH, .y = chunk_position.y + CHUNK_HEIGHT};
  Chunk chunk = {.id = new_chunk_id, .aa = chunk_position, .bb = bb, .neighbour_ids = EMPTY_CHUNK_NEIGHBOURS};
  memset(chunk.cells, DEAD, CHUNK_N_CELLS * sizeof(Cell));

  for (CompassPoint comp_dir = NORTH; comp_dir < CHUNK_N_NEIGHBOURS; ++comp_dir) {
    const Vec2 neighbour_v = Vec2_add(chunk_position, chunk_neighbour_deltas[comp_dir]);
    for (size_t neighbour_id = 0; neighbour_id < world->n_chunks; ++neighbour_id) {
      if (!Vec2_eq(world->chunks[neighbour_id].aa, neighbour_v))
        continue;

      chunk.neighbour_ids[comp_dir] = neighbour_id;
      world->chunks[neighbour_id].neighbour_ids[(comp_dir + 4) % CHUNK_N_NEIGHBOURS] = new_chunk_id;
      break;
    }
  }

  world->chunks[new_chunk_id] = chunk;

  return SUCCESS;
}

void World_reset(World* world) {
  world->population = world->n_births = world->n_deaths = 0;
  world->generation = world->n_chunks = 0;
  world->generation_tick_cooldown_ms = 0;
  world->is_running = 0;

  World_new_chunk(world, Vec2_origin);
}

Result World_chunk_find(World* world, const Vec2 search_v, Chunk** chunk) {
  const Vec2 chunk_position = {SDL_floor((float)search_v.x / CHUNK_WIDTH) * CHUNK_WIDTH, SDL_floor((float)search_v.y / CHUNK_HEIGHT) * CHUNK_HEIGHT};
  for (size_t i = 0; i < world->n_chunks; ++i) {
    Chunk* predicate = &world->chunks[i];
    if (!Vec2_eq(predicate->aa, chunk_position))
      continue;

    *chunk = predicate;
    return SUCCESS;
  }
  return ERROR;
}

void Chunk_stage_iteration(World* world, Chunk* chunk) {
  chunk->n_deaths = chunk->n_births = chunk->population = 0;

  for (size_t y = 0; y < CHUNK_HEIGHT; ++y) {
    for (size_t x = 0; x < CHUNK_WIDTH; ++x) {
      const Vec2 v = {x, y};
      const Cell cell = chunk->cells[x][y];

      const size_t n_neighbours = Chunk_live_neighbour_count(world, chunk, v);

      if (cell) {
        if (n_neighbours < 2 || n_neighbours > 3)
          chunk->deaths[chunk->n_deaths++] = v;
        else
          ++chunk->population;
      } else if (!cell && n_neighbours == 3) {
        chunk->births[chunk->n_births++] = v;
        ++chunk->population;
      }
    }
  }
}

void Chunk_commit_iteration(World* world, Chunk* chunk) {
  for (size_t i = 0; i < chunk->n_deaths; ++i) {
    const Vec2 v = chunk->deaths[i];
    chunk->cells[v.x][v.y] = DEAD;
  }

  for (size_t i = 0; i < chunk->n_births; ++i) {
    const Vec2 v = chunk->births[i];
    chunk->cells[v.x][v.y] = ALIVE;
  }
}

void World_iterate(World* world) {
  if (!world->is_running || world->generation_tick_cooldown_ms)
    return;

  world->n_births = world->n_deaths = world->population = 0;

  for (size_t i = 0; i < world->n_chunks; ++i)
    Chunk_stage_iteration(world, &world->chunks[i]);

  for (size_t i = 0; i < world->n_chunks; ++i) {
    Chunk* chunk = &world->chunks[i];
    Chunk_commit_iteration(world, chunk);
    world->n_deaths += chunk->n_deaths;
    world->n_births += chunk->n_births;
    world->population += chunk->population;
  }

  ++world->generation;

  world->generation_tick_cooldown_ms = SIMULATION_TICK;
}
