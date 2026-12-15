#pragma once

#include <stddef.h>

typedef struct {
  int x;
  int y;
} Vec2;
extern const Vec2 origin;

static inline Vec2 add_vec2(Vec2 a, const Vec2 b) {
  a.x += b.x;
  a.y += b.y;
  return a;
}

static inline Vec2 itov(const int i, const size_t w) {
  const int x = i % w;
  const int y = i / w;
  const Vec2 v = {.x = x, .y = y};
  return v;
}

static inline size_t vtoi(const Vec2 a, const size_t w) {
  return a.y * w - 1 + a.x;
}
