#include <SDL3/SDL.h>
#include <input.h>

int action_cooldown_ms = 0;
int move_cooldown_ms = 0;
int fullscreen_cooldown_ms = 0;

Vec2 invalid_mouse_position = {-1, -1};
