#pragma once

#include <geometry.h>
#include <text.h>

#define N_NEIGHBOURS 8
#define CHUNK_N_NEIGHBOURS 8

#define MAX_CHUNKS 4098
#define CHUNK_WIDTH 8
#define CHUNK_HEIGHT 8
#define CHUNK_N_CELLS ((CHUNK_WIDTH) * (CHUNK_HEIGHT))
#define EMPTY_CHUNK_NEIGHBOURS {-1, -1, -1, -1, -1, -1, -1, -1}
#define DEFAULT_N_CHUNKS 4

#define SIMULATION_TICK 50

typedef enum : char {
  DEAD,
  ALIVE,
} Cell;

typedef struct {
  size_t id;
  size_t n_deaths;
  size_t n_births;
  size_t population;
  Vec2 aa;
  Vec2 bb;
  int neighbour_ids[CHUNK_N_NEIGHBOURS];
  size_t cells[CHUNK_WIDTH][CHUNK_HEIGHT];
  Vec2 deaths[CHUNK_N_CELLS];
  Vec2 births[CHUNK_N_CELLS];
} Chunk;

typedef struct {
  int is_running;
  size_t n_chunks;
  size_t generation;
  size_t generation_tick_cooldown_ms;
  size_t n_births;
  size_t n_deaths;
  size_t population;
  Chunk chunks[MAX_CHUNKS];
} World;

extern const Vec2 Chunk_aa;
extern const Vec2 Chunk_bb;
extern const Vec2 neighbour_vectors[N_NEIGHBOURS];
extern const Vec2 chunk_neighbour_deltas[CHUNK_N_NEIGHBOURS];
extern const Vec2 test_chunk_positions[DEFAULT_N_CHUNKS];

void World_reset(World* world);
Result World_new_chunk(World* world, const Vec2 v);
Result World_chunk_find(World* world, const Vec2 v, Chunk** chunk);
void World_iterate(World* world);

Result Chunk_cell_get(const Chunk* chunk, const Vec2 v, Cell* cell);
Result Chunk_cell_set(Chunk* chunk, const Vec2 v, const Cell cell);
size_t Chunk_live_neighbour_count(const World* world, Chunk* chunk, const Vec2 cell);
void Chunk_stage_iteration(World* world, Chunk* chunk);
void Chunk_commit_iteration(World* world, Chunk* chunk);
