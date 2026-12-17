#pragma once

#include <SDL3/SDL_log.h>
#include <stddef.h>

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
