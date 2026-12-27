/**
 * @file ending.c
 * @brief The results of a level and of the whole run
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

#include "ending.h"
#include "menu.h"

// Steps per second.
#define TICKS 60

int ending_percent(int part, int all) {
  return all <= 0 ? 100 : part * 100 / all;
}

const char *ending_time(int ticks) {
  int seconds = ticks / TICKS;
  return TextFormat("%d:%02d", seconds / 60, seconds % 60);
}

const char *ending_rank(const tally_t *t) {
  int kills = ending_percent(t->kills, t->enemies);
  int secrets = ending_percent(t->secrets, t->secret_total);
  if (kills == 100 && secrets == 100)
    return "Keeper";
  return kills >= 75 ? "Hunter" : "Survivor";
}

/**
 * @brief Draw one counter as a percentage
 *
 * @param row row number
 * @param name label
 * @param part counted
 * @param all total
 * @return none
 */
static void draw_part(int row, const char *name, int part, int all) {
  menu_row(row, name, TextFormat("%d%%", ending_percent(part, all)), 0);
}

void ending_draw(const char *title, const tally_t *t, int ticks) {
  menu_title(title);
  draw_part(0, "Kills", t->kills, t->enemies);
  draw_part(1, "Items", t->items, t->item_total);
  draw_part(2, "Secrets", t->secrets, t->secret_total);
  menu_row(3, "Time", ending_time(ticks), 0);
  menu_row(4, "Score", TextFormat("%d", t->score), 0);
}
