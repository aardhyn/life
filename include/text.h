#pragma once

#include <SDL3_ttf/SDL_ttf.h>
#include <geometry.h>
#include <util.h>
#include <wchar.h>

#define BUFFER_WIDTH_CHARS 60
#define BUFFER_HEIGHT_CHARS 17

#define FONT_FILEPATH "./data/MxPlus_IBM_VGA_8x16.ttf"
#define FONT_CHAR_WIDTH 8
#define FONT_CHAR_HEIGHT 16
#define FONT_CHAR_COUNT 9829

#define SPACE L' ';
#define BULLET L'•'

typedef wchar_t TextBuffer[BUFFER_HEIGHT_CHARS][BUFFER_WIDTH_CHARS];

extern SDL_Texture* glyphs[FONT_CHAR_COUNT];
extern TextBuffer text_buffer;
extern SDL_FRect char_render_rect;

Result build_glyph_set(TTF_Font* font, SDL_Renderer* renderer);
void destroy_glyph_set();
void clear();
Result draw_char(const Vec2 v, const wchar_t c);
Result draw_string(const Vec2 v, const wchar_t* s, const size_t w);
Result draw_buffer(SDL_Renderer* renderer);
