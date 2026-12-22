#ifdef _WIN32
#define _CRT_SECURE_NO_DEPRECATE
#endif
#define SDL_MAIN_USE_CALLBACKS 1

#include <SDL3/SDL.h>
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_keycode.h>
#include <SDL3/SDL_main.h>
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>
#include <SDL3/SDL_video.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <assert.h>
#include <automata.h>
#include <geometry.h>
#include <input.h>
#include <math.h>
#include <stddef.h>
#include <str.h>
#include <text.h>
#include <wchar.h>

#define REVERSE_DOMAIN_NAME "com.aardhyn.life"
#define VERSION "1.0.0"

#define WINDOW_TITLE "Life"
#define WINDOW_WIDTH (BUFFER_WIDTH_CHARS) * (FONT_CHAR_WIDTH)
#define WINDOW_HEIGHT (BUFFER_HEIGHT_CHARS) * (FONT_CHAR_HEIGHT)
#define WINDOW_SCALE 2.0f

#define SECOND_MS 1000
#define BLINK_PHASE_MS 256

#define GENERATION_TEXT_INDEX 4
#define POPULATION_TEXT_INDEX 29
#define BIRTHS_TEXT_INDEX 42
#define DEATHS_TEXT_INDEX 53

SDL_Window* window = nullptr;
SDL_Renderer* renderer = nullptr;
Input input = {};
TTF_Font* font = nullptr;

Vec2 window_size = {};
Vec2 renderer_size = {};
Vec2 renderer_offset = {}; // offset due to letterboxing in fullscreen
Vec2 renderer_scale = {};

Uint32 dt = 0;
int fullscreen = 0;
Uint32 last_dt = 0;
int blink_phase_ms = BLINK_PHASE_MS;

const Vec2 camera_origin_v = {-(BUFFER_WIDTH_CHARS / 2 - (CHUNK_WIDTH / 2)), -(BUFFER_HEIGHT_CHARS / 2 - CHUNK_HEIGHT / 2)};

Vec2 camera_v = camera_origin_v;
Vec2 world_v = {0, 0};

wchar_t ribbon[BUFFER_WIDTH_CHARS] = L"Gen                        ☻            ▲          ▼        ";
wchar_t s_generation[8] = L"        ";
wchar_t s_population[8] = L"        ";
wchar_t s_n_deaths[6] = L"      ";
wchar_t s_n_births[6] = L"      ";

World world;

SDL_AppResult SDL_AppInit(void** appState, int argc, char* argv[]) {
  if (!SDL_SetAppMetadata(WINDOW_TITLE, VERSION, REVERSE_DOMAIN_NAME)) {
    SDL_Log("Failed to set app metadata: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
    SDL_Log("Failed to init SDL: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  // font
  if (!TTF_Init()) {
    SDL_Log("Failed to init SDL_ttf: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  font = TTF_OpenFont(FONT_FILEPATH, 16);
  if (!font) {
    SDL_Log("Failed to open font: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  // Window and Renderer
  if (!SDL_CreateWindowAndRenderer(WINDOW_TITLE, WINDOW_WIDTH * WINDOW_SCALE, WINDOW_HEIGHT * WINDOW_SCALE, 0, &window, &renderer)) {
    SDL_Log("Failed to create window and renderer: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  if (!SDL_SetRenderVSync(renderer, 1)) {
    SDL_Log("Failed to set VSYNC: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  if (!SDL_SetDefaultTextureScaleMode(renderer, SDL_SCALEMODE_PIXELART)) {
    SDL_Log("Failed to set render scale mode: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  if (!SDL_HideCursor()) {
    SDL_Log("Failed to hide cursor: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  if (!SDL_SetRenderLogicalPresentation(renderer, WINDOW_WIDTH * WINDOW_SCALE, WINDOW_HEIGHT * WINDOW_SCALE, SDL_LOGICAL_PRESENTATION_LETTERBOX)) {
    SDL_Log("Failed to set logical presentation: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  if (!SDL_SetRenderScale(renderer, WINDOW_SCALE, WINDOW_SCALE)) {
    SDL_Log("Failed to set render scale: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  build_glyph_set(font, renderer);

  clear();

  World_reset(&world);

  input.mouse_position = invalid_mouse_position;

  SDL_Log("Game initalized.");

  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void* appState, SDL_Event* event) {
  int keycode = -1, is_keydown = 0, is_mousebutton_down = 0;
  switch (event->type) {
    case SDL_EVENT_KEY_DOWN:
    case SDL_EVENT_KEY_UP:
      keycode = event->key.key;
      is_keydown = event->type == SDL_EVENT_KEY_DOWN;
      switch (keycode) {
        case SDLK_UP:
        case SDLK_W:
          input.up = is_keydown;
          break;
        case SDLK_S:
        case SDLK_DOWN:
          input.down = is_keydown;
          break;
        case SDLK_A:
        case SDLK_LEFT:
          input.left = is_keydown;
          break;
        case SDLK_D:
        case SDLK_RIGHT:
          input.right = is_keydown;
          break;
        case SDLK_RETURN:
          input.toggle_run = is_keydown;
          break;
        case SDLK_F:
          if (fullscreen_cooldown_ms > 0) break;
          if (!SDL_SetWindowFullscreen(window, fullscreen = !fullscreen)) {
            SDL_Log("Failed to set window fullscreen %s", SDL_GetError());
            return SDL_APP_FAILURE;
          }
          fullscreen_cooldown_ms = FULLSCREEN_COOLDOWN_MS;
          break;
        case SDLK_R:
          input.reset = is_keydown;
          break;
        case SDLK_Q:
        case SDLK_ESCAPE:
          return SDL_APP_SUCCESS;
          break;
      }
      break;
    case SDL_EVENT_MOUSE_BUTTON_DOWN:
    case SDL_EVENT_MOUSE_BUTTON_UP:
      input.draw = event->type == SDL_EVENT_MOUSE_BUTTON_DOWN;
      break;
    case SDL_EVENT_WINDOW_MOUSE_LEAVE:
      input.mouse_position = invalid_mouse_position;
      break;
    case SDL_EVENT_MOUSE_MOTION:
      static float x, y;
      SDL_GetMouseState(&x, &y);

      input.mouse_position.x = (int)((x - renderer_offset.x) / FONT_CHAR_WIDTH / WINDOW_SCALE) / renderer_scale.x;
      input.mouse_position.y = (int)((y - renderer_offset.y) / FONT_CHAR_HEIGHT / WINDOW_SCALE) / renderer_scale.y;
      break;
    case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
      SDL_Log("Window size changed.");
      SDL_GetCurrentRenderOutputSize(renderer, &renderer_size.x, &renderer_size.y);
      SDL_GetWindowSizeInPixels(window, &window_size.x, &window_size.y);
      renderer_offset.x = (window_size.x - renderer_size.x) / 2;
      renderer_offset.y = (window_size.y - renderer_size.y) / 2;

      renderer_scale.x = (float)renderer_size.x / (WINDOW_WIDTH * WINDOW_SCALE);
      renderer_scale.y = (float)renderer_size.y / (WINDOW_HEIGHT * WINDOW_SCALE);
      break;
    case SDL_EVENT_QUIT:
      return SDL_APP_SUCCESS;
      break;
  }

  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void* appState) {
  const Uint32 t = SDL_GetTicks();
  dt = t - last_dt;
  last_dt = t;

  if (action_cooldown_ms)
    action_cooldown_ms = max(action_cooldown_ms - dt, 0);
  if (fullscreen_cooldown_ms)
    fullscreen_cooldown_ms = max(fullscreen_cooldown_ms - dt, 0);
  if (world.generation_tick_cooldown_ms)
    world.generation_tick_cooldown_ms = max(world.generation_tick_cooldown_ms - dt, 0);
  if (move_cooldown_ms)
    move_cooldown_ms = max(move_cooldown_ms - dt, 0);

  blink_phase_ms = blink_phase_ms ? max(blink_phase_ms - dt, 0) : BLINK_PHASE_MS;

  const int can_draw = valid_mouse(input.mouse_position) && input.mouse_position.y > 0;
  if (can_draw && input.draw) {
    const Vec2 mouse_world_v = Vec2_add(camera_v, input.mouse_position);
    Chunk* chunk = nullptr;
    if (World_chunk_find(&world, mouse_world_v, &chunk)) {
      const Vec2 camera_chunk_v = Vec2_sub(mouse_world_v, chunk->aa);
      if (Chunk_cell_set(chunk, camera_chunk_v, ALIVE) && !world.is_running) {
        ++chunk->n_births;
        ++world.population;
      }
    }
  }

  if (!action_cooldown_ms) {
    if (input.reset) {
      World_reset(&world);
      camera_v = camera_origin_v;
      action_cooldown_ms = INPUT_COOLDOWN_MS;
    } else if (input.toggle_run) {
      world.is_running = !world.is_running;
      action_cooldown_ms = INPUT_COOLDOWN_MS;
    }
  }

  if (!move_cooldown_ms) {
    if (input.up) --camera_v.y;
    if (input.down) ++camera_v.y;
    if (input.left) --camera_v.x;
    if (input.right) ++camera_v.x;

    move_cooldown_ms = MOVE_COOLDOWN_MS;
  }

  World_iterate(&world);

  swprintf(s_generation, 8, L"%-8d", world.generation);
  swprintf(s_population, 8, L"%-8d", world.population);
  swprintf(s_n_births, 6, L"%-6d", world.n_births);
  swprintf(s_n_deaths, 6, L"%-6d", world.n_deaths);
  w_string_insert(ribbon, s_generation, GENERATION_TEXT_INDEX);
  w_string_insert(ribbon, s_population, POPULATION_TEXT_INDEX);
  w_string_insert(ribbon, s_n_births, BIRTHS_TEXT_INDEX);
  w_string_insert(ribbon, s_n_deaths, DEATHS_TEXT_INDEX);

  clear();

  for (size_t y = 1; y < BUFFER_HEIGHT_CHARS; ++y) {
    for (size_t x = 0; x < BUFFER_WIDTH_CHARS; ++x) {
      const Vec2 render_v = {.x = x, .y = y};
      const Vec2 camera_world_v = Vec2_add(camera_v, render_v);

      Chunk* chunk = nullptr;
      if (World_chunk_find(&world, camera_world_v, &chunk)) {
        const Vec2 camera_chunk_v = Vec2_sub(camera_world_v, chunk->aa);
        Cell cell = DEAD;
        Chunk_cell_get(chunk, camera_chunk_v, &cell);
        draw_char(render_v, cell ? L'█' : L'·');
      } else {
        draw_char(render_v, L'░');
      }
    }
  }

  draw_string(Vec2_origin, ribbon, BUFFER_WIDTH_CHARS);

  if (can_draw)
    draw_char(input.mouse_position, blink_phase_ms < BLINK_PHASE_MS / 2 ? L'█' : L' ');

  SDL_RenderClear(renderer);
  if (!draw_buffer(renderer)) {
    SDL_Log("Failed to render screen buffer.");
    return SDL_APP_FAILURE;
  }
  SDL_RenderPresent(renderer);

  return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void* appState, SDL_AppResult result) {
  TTF_CloseFont(font);
  destroy_glyph_set();
  SDL_Log("Game quit.");
}
