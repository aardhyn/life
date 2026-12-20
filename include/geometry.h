#pragma once

#include <SDL3/SDL_log.h>
#include <stddef.h>

#include "util.h"

typedef enum {
  UP,
  DOWN,
  LEFT,
  RIGHT
} OrdinalDirection;

typedef enum {
  NORTH,
  NORTH_EAST,
  EAST,
  SOUTH_EAST,
  SOUTH,
  SOUTH_WEST,
  WEST,
  NORTH_WEST,
} CompassPoint;

typedef struct {
  int x;
  int y;
} Vec2;
extern const Vec2 Vec2_origin;

static inline Vec2 Vec2_add(Vec2 a, const Vec2 b) {
  a.x += b.x;
  a.y += b.y;
  return a;
}

static inline Vec2 Vec2_sub(Vec2 a, const Vec2 b) {
  a.x -= b.x;
  a.y -= b.y;
  return a;
}

static inline Vec2 itov(const int i, const size_t w) {
  const int x = i % w;
  const int y = i / w;
  const Vec2 v = {.x = x, .y = y};
  return v;
}

static inline void Vec2_log(const char* str, const Vec2 v) { SDL_Log("%s: {%d, %d}", str, v.x, v.y); }

static inline int Vec2_contains(const Vec2 aa, const Vec2 bb, const Vec2 v) { return v.x >= aa.x && v.y >= aa.y && v.x < bb.x && v.y < bb.y; }

static inline int Vec2_eq(const Vec2 a, const Vec2 b) { return a.x == b.x && a.y == b.y; }

static Result get_compass_direction(const Vec2 aa, const Vec2 bb, const Vec2 v, CompassPoint* compass_point) {
  if (Vec2_contains(aa, bb, v)) return ERROR;

  if (v.x < aa.x) {
    if (v.y < aa.y)
      *compass_point = NORTH_WEST;
    else if (v.y >= bb.y)
      *compass_point = SOUTH_WEST;
    else
      *compass_point = WEST;
  } else if (v.x >= bb.x) {
    if (v.y < aa.y)
      *compass_point = NORTH_EAST;
    else if (v.y >= bb.y)
      *compass_point = SOUTH_EAST;
    else
      *compass_point = EAST;
  } else {
    if (v.y < aa.y)
      *compass_point = NORTH;
    else if (v.y >= bb.y)
      *compass_point = SOUTH;
    else {
      return ERROR;
    }
  }
  return SUCCESS;
}
