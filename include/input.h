#pragma once

#include <SDL3/SDL_keycode.h>
#include <geometry.h>

#define INPUT_COOLDOWN_MS 200
#define FULLSCREEN_COOLDOWN_MS 150

extern int input_cooldown_ms;
extern int fullscreen_cooldown_ms;

extern Vec2 invalid_mouse_position;

typedef struct {
  int up;
  int down;
  int left;
  int right;
  int toggle_run;
  int reset;
  int quit;
  int draw;
  Vec2 mouse_position;
} Input;

typedef enum {
  NONE,
  UP,
  DOWN,
  LEFT,
  RIGHT
} Direction;

Direction get_direction(const Input input);

static inline int valid_mouse(const Vec2 mouse) { return mouse.x != -1; }
