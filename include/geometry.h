#pragma once

typedef struct {
  int x;
  int y;
} Vec2;
extern const Vec2 origin;

static inline Vec2 itov(const int i, const int w) {
  const int x = i % w;
  const int y = i / w;
  const Vec2 v = {.x = x, .y = y};
  return v;
}
