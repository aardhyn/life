#include <SDL3/SDL.h>
#include <input.h>

int input_cooldown_ms = 0;
int fullscreen_cooldown_ms = 0;

Vec2 invalid_mouse_position = {-1, -1};

Direction get_direction(const Input input) {
  if (input.up && !input.down) return UP;
  if (input.down && !input.up) return DOWN;
  if (input.left && !input.right) return LEFT;
  if (input.right && !input.left) return RIGHT;
  return NONE;
}
