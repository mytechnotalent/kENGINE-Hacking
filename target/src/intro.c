/**
 * @file intro.c
 * @brief The story before the first level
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

#include "intro.h"
#include "menu.h"
#include "raylib.h"
#include <string.h>

// Letters per second.
#define SPEED 40.0f
// Number of pages.
#define PAGES 3
// A time long enough for every page, in seconds.
#define LONG_AGO 1000.0f

// The story.
static const char *const TEXT[PAGES] = {
    "The keep has been silent for ten years.",
    "Last night its lamps were lit again.",
    "You carry one pistol and fifty bullets. Go in."};

int intro_letters(const intro_t *t) {
  int all = t->page < PAGES ? (int)strlen(TEXT[t->page]) : 0;
  int now = (int)(t->time * SPEED);
  return now < all ? now : all;
}

/**
 * @brief Show the whole page, or turn it when it is already whole
 *
 * @param t text state before the end
 * @return none
 */
static void turn_page(intro_t *t) {
  bool full = intro_letters(t) == (int)strlen(TEXT[t->page]);
  t->page += full ? 1 : 0;
  t->time = full ? 0.0f : LONG_AGO;
}

bool intro_tick(intro_t *t, bool press, float dt) {
  t->time += dt;
  if (press && t->page < PAGES)
    turn_page(t);
  return t->page >= PAGES;
}

void intro_draw(const intro_t *t) {
  if (t->page >= PAGES)
    return;
  menu_note(0.45f, TextSubtext(TEXT[t->page], 0, intro_letters(t)));
  menu_note(0.9f, "Enter");
}
