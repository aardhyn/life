#include <SDL3/SDL_log.h>
#include <str.h>

void w_string_insert(wchar_t* dest, const wchar_t* str, const size_t index) {
  for (size_t i = 0; str[i] != '\0'; ++i) {
    dest[i + index] = str[i];
  }
}
