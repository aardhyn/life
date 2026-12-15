#pragma once

#include <SDL3/SDL_keycode.h>

#define INPUT_COOLDOWN_MS 150
extern int input_cooldown_ms;
extern int fullscreen_cooldown_ms;

typedef struct {
  int up;
  int down;
  int left;
  int right;
  int start;
  int stop;
  int reset;
  int quit;
} Input;

typedef enum {
  NONE,
  UP,
  DOWN,
  LEFT,
  RIGHT
} Direction;

Direction get_direction(const Input input);
