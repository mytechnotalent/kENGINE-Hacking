/**
 * @file credits.c
 * @brief Scrolling credits
 * @author Kevin Thomas
 * @date December 26, 2026
 *
 * MIT License
 *
 * Copyright (c) 2026 Kevin Thomas
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to
 * deal in the Software without restriction, including without limitation the
 * rights to use, copy, modify, merge, publish, distribute, sublicense, and/or
 * sell copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS
 * IN THE SOFTWARE.
 */

#include "credits.h"
#include "menu.h"
#include "raylib.h"
#include "version.h"

// Screen heights per second.
#define SPEED 0.08f
// How much faster the text moves while a key is held.
#define FAST 4.0f
// Distance between two lines in screen heights.
#define LINE 0.055f

// The text. A line that begins with '*' is a heading.
static const char *const TEXT[] = {
    "*" VERSION_TITLE,
    "",
    "*Author",
    "Kevin Thomas",
    "",
    "*Built with",
    "C, clang and make",
    "raylib for window, pictures, sound and input",
    "",
    "*Pictures",
    "drawn by scripts in Aseprite",
    "",
    "*Maps",
    "carved by a script in Python",
    "stored in the file format of Tiled",
    "",
    "*Sounds",
    "made from waves and noise with SoX",
    "",
    "*License",
    "MIT License",
    "",
    "",
    "Thank you for playing."};

int credits_count(void) { return (int)(sizeof(TEXT) / sizeof(TEXT[0])); }

const char *credits_line(int i) { return TEXT[i]; }

float credits_height(const credits_t *c, int i) {
  return 1.0f + (float)i * LINE - c->scroll;
}

bool credits_tick(credits_t *c, bool fast, float dt) {
  c->scroll += (fast ? SPEED * FAST : SPEED) * dt;
  return credits_height(c, credits_count() - 1) < -LINE;
}

/**
 * @brief Draw a heading in the middle of the window
 *
 * @param at height, 0 to 1
 * @param text heading without its mark
 * @return none
 */
static void heading(float at, const char *text) {
  int h = GetScreenHeight(), size = h / 22;
  int x = (GetScreenWidth() - MeasureText(text, size)) / 2;
  DrawText(text, x, (int)(at * (float)h), size, GOLD);
}

/**
 * @brief Draw one line
 *
 * @param at height, 0 to 1
 * @param text line
 * @return none
 */
static void draw_line(float at, const char *text) {
  if (text[0] == '*')
    heading(at, text + 1);
  else
    menu_note(at, text);
}

void credits_draw(const credits_t *c) {
  DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.85f));
  for (int i = 0; i < credits_count(); ++i) {
    float at = credits_height(c, i);
    if (at > -LINE && at < 1.0f)
      draw_line(at, credits_line(i));
  }
}
