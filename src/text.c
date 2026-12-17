#include <SDL3_ttf/SDL_ttf.h>
#include <color.h>
#include <stddef.h>
#include <text.h>
#include <wchar.h>

SDL_Texture* glyph_set[FONT_CHAR_COUNT];
TextBuffer text_buffer = {};
SDL_FRect char_render_rect = {-1, -1, FONT_CHAR_WIDTH, FONT_CHAR_HEIGHT};

Result build_glyph_set(TTF_Font* font, SDL_Renderer* renderer) {
  for (wchar_t character = 0; character < FONT_CHAR_COUNT; ++character) {
    SDL_Surface* surface = TTF_RenderGlyph_Solid(font, character, COLOR_TEXT);
    if (!surface) {
      SDL_Log("Failed to create texture: %s\n", SDL_GetError());
      return ERROR;
    }

    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (!texture) {
      SDL_Log("Failed to create texture: %s\n", SDL_GetError());
      SDL_DestroySurface(surface);
      return ERROR;
    }
    SDL_DestroySurface(surface);

    glyph_set[character] = texture;
  }

  return SUCCESS;
}

void destroy_glyph_set() {
  for (size_t i = 0; i < FONT_CHAR_COUNT; ++i)
    SDL_DestroyTexture(glyph_set[i]);
}

void clear() {
  for (size_t y = 0; y < BUFFER_HEIGHT_CHARS; ++y)
    for (size_t x = 0; x < BUFFER_WIDTH_CHARS; ++x)
      text_buffer[y][x] = SPACE;
}

Result draw_char(const Vec2 v, const wchar_t c) {
  if (v.x < 0 || v.y < 0 || v.x >= BUFFER_WIDTH_CHARS || v.y >= BUFFER_HEIGHT_CHARS) {
    SDL_Log("character destination out of bounds.");
    return ERROR;
  }

  text_buffer[v.y][v.x] = c;
  return SUCCESS;
}

Result draw_string(const Vec2 v, const wchar_t* s, const size_t w) {
  if (v.x < 0 || v.y < 0 || v.x > BUFFER_WIDTH_CHARS || v.y > BUFFER_HEIGHT_CHARS || v.x + w > BUFFER_WIDTH_CHARS) {
    SDL_Log("string destination out of bounds.");
    return ERROR;
  }

  for (size_t i = 0; i < w; ++i)
    text_buffer[v.y][v.x + i] = s[i];

  return SUCCESS;
}

Result draw_buffer(SDL_Renderer* renderer) {
  for (size_t y = 0; y < BUFFER_HEIGHT_CHARS; ++y) {
    for (size_t x = 0; x < BUFFER_WIDTH_CHARS; ++x) {
      const wchar_t c = text_buffer[y][x];
      if (c > FONT_CHAR_COUNT) return ERROR;

      // SDL_Log("%c %d", c, c);

      SDL_Texture* glyph = glyph_set[c];

      char_render_rect.x = x * FONT_CHAR_WIDTH;
      char_render_rect.y = y * FONT_CHAR_HEIGHT;
      SDL_RenderTexture(renderer, glyph, NULL, &char_render_rect);
    }
  }

  return SUCCESS;
}
