/**
 * @file cave.c
 * @brief The rules of Lantern Cave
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

#include "cave.h"
#include <stdlib.h>
#include <string.h>

// A shade rests in every third turn, so the player can get away.
#define REST 3

// Neighbor steps.
static const cell_t DIRS[4] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

bool cave_same(cell_t a, cell_t b) { return a.x == b.x && a.y == b.y; }

bool cave_open(const cave_t *c, cell_t at) {
  return at.x >= 0 && at.y >= 0 && at.x < CAVE_COLS && at.y < CAVE_ROWS &&
         c->rock[at.y][at.x] == '.';
}

bool cave_light(const cave_t *c, cell_t at) {
  for (const lamp_t *l = c->lamps; l < c->lamps + c->lamp_count; ++l)
    if (l->lit && abs(l->at.x - at.x) <= 1 && abs(l->at.y - at.y) <= 1)
      return true;
  return false;
}

int cave_left(const cave_t *c) {
  int n = 0;
  for (int i = 0; i < c->lamp_count; ++i)
    n += !c->lamps[i].lit;
  return n;
}

/**
 * @brief Number of a cell, counted row by row
 *
 * @param at cell
 * @return 0 to CAVE_CELLS - 1
 */
static int index_of(cell_t at) { return at.y * CAVE_COLS + at.x; }

// What a walker sees, cell by cell, with the cells of each row side by side.
static char text[CAVE_CELLS];
static const char *rows[CAVE_ROWS];

void cave_field(const cave_t *c, view_fn view, cell_t from, field_t *f) {
  for (int i = 0; i < CAVE_CELLS; ++i)
    text[i] = view(c, (cell_t){i % CAVE_COLS, i / CAVE_COLS});
  for (int y = 0; y < CAVE_ROWS; ++y)
    rows[y] = text + y * CAVE_COLS;
  path_field(f, &(grid_t){CAVE_COLS, CAVE_ROWS, rows}, from);
}

/**
 * @brief What a shade sees on a cell
 *
 * @param c cave
 * @param at cell
 * @return '#' for rock and light, '.' for dark floor
 */
static char shade_view(const cave_t *c, cell_t at) {
  return cave_open(c, at) && !cave_light(c, at) ? '.' : '#';
}

void cave_measure(const cave_t *c, cell_t from, field_t *f) {
  cave_field(c, shade_view, from, f);
}

/**
 * @brief Light the lamp under the player and take its oil
 *
 * @param c cave
 * @return none
 */
static void light_lamp(cave_t *c) {
  for (lamp_t *l = c->lamps; l < c->lamps + c->lamp_count; ++l)
    if (!l->lit && cave_same(l->at, c->player)) {
      l->lit = true;
      c->oil = c->oil + OIL_LAMP > OIL_MAX ? OIL_MAX : c->oil + OIL_LAMP;
    }
}

/**
 * @brief Whether a shade stands on a cell
 *
 * @param c cave
 * @param at cell
 * @return true when one does
 */
static bool haunted(const cave_t *c, cell_t at) {
  for (int i = 0; i < c->shade_count; ++i)
    if (cave_same(c->shades[i], at))
      return true;
  return false;
}

/**
 * @brief Steps from a cell to the player
 *
 * @param c cave
 * @param f steps measured from the player
 * @param at cell
 * @return steps, a large number when there is no way or a shade is there
 */
static int steps_at(const cave_t *c, const field_t *f, cell_t at) {
  int d = cave_open(c, at) ? f->dist[index_of(at)] : -1;
  return d < 0 || haunted(c, at) ? CAVE_CELLS : d;
}

/**
 * @brief Best cell for a shade that wants the player
 *
 * @param c cave
 * @param f steps measured from the player
 * @param from cell of the shade
 * @return a neighbor that is nearer, or the same cell
 */
static cell_t creep(const cave_t *c, const field_t *f, cell_t from) {
  cell_t best = from;
  for (int d = 0; d < 4; ++d) {
    cell_t to = {from.x + DIRS[d].x, from.y + DIRS[d].y};
    best = steps_at(c, f, to) < f->dist[index_of(best)] ? to : best;
  }
  return best;
}

/**
 * @brief Let every shade walk, except in the turns they rest
 *
 * @param c cave
 * @return none
 */
static void creep_all(cave_t *c) {
  static field_t f;
  cave_measure(c, c->player, &f);
  for (int i = 0; c->turn % REST != 0 && i < c->shade_count; ++i)
    c->shades[i] = creep(c, &f, c->shades[i]);
}

/**
 * @brief How the turn has ended
 *
 * @param c cave after the player and the shades have walked
 * @return state
 */
static cave_end_t judge(const cave_t *c) {
  if (haunted(c, c->player))
    return CAVE_CAUGHT;
  if (cave_left(c) == 0 && cave_same(c->player, c->out))
    return CAVE_WON;
  return c->oil <= 0 ? CAVE_DARK : CAVE_PLAYING;
}

/**
 * @brief Let everything happen that follows the player's step
 *
 * @param c cave
 * @return none
 */
static void pass_turn(cave_t *c) {
  --c->oil, ++c->turn, light_lamp(c), c->end = judge(c);
  if (c->end == CAVE_PLAYING)
    creep_all(c), c->end = judge(c);
}

bool cave_step(cave_t *c, int dx, int dy) {
  cell_t to = {c->player.x + dx, c->player.y + dy};
  if (c->end != CAVE_PLAYING || abs(dx) + abs(dy) > 1 || !cave_open(c, to))
    return false;
  c->player = to;
  return pass_turn(c), true;
}

/**
 * @brief Sign for the thing on a cell of floor
 *
 * @param c cave
 * @param at cell
 * @return sign, '.' or '+' when there is nothing
 */
static char thing_mark(const cave_t *c, cell_t at) {
  for (int i = 0; i < c->lamp_count; ++i)
    if (cave_same(at, c->lamps[i].at))
      return c->lamps[i].lit ? 'O' : 'o';
  if (cave_same(at, c->out))
    return '>';
  return cave_light(c, at) ? '+' : '.';
}

char cave_mark(const cave_t *c, cell_t at) {
  if (!cave_open(c, at))
    return '#';
  if (haunted(c, at))
    return 'S';
  return cave_same(at, c->player) ? '@' : thing_mark(c, at);
}
