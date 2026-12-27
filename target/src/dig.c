/**
 * @file dig.c
 * @brief Digging caves by chance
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

#include "dig.h"
#include "guide.h"
#include <string.h>

// Cells of floor in a cave, out of 24 * 14 = 336.
#define FLOOR 150
// Fewest steps between the player and a shade at the start.
#define FAR_AWAY 8
// After this many bad caves there is one shade less.
#define PATIENCE 20

// Neighbor steps.
static const cell_t DIRS[4] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

/**
 * @brief Fill a cave with rock
 *
 * @param c cave, everything else is set to 0
 * @return none
 */
static void fill(cave_t *c) {
  memset(c, 0, sizeof(*c));
  for (int y = 0; y < CAVE_ROWS; ++y)
    memset(c->rock[y], '#', CAVE_COLS);
}

/**
 * @brief Take one step by chance, but never onto the edge
 *
 * @param r chance
 * @param at cell
 * @return next cell
 */
static cell_t stagger(rng_t *r, cell_t at) {
  cell_t d = DIRS[rng_range(r, 0, 3)], to = {at.x + d.x, at.y + d.y};
  bool ok = to.x > 0 && to.x < CAVE_COLS - 1 && to.y > 0;
  return ok && to.y < CAVE_ROWS - 1 ? to : at;
}

/**
 * @brief Dig the floor by staggering through the rock
 *
 * One walk makes one connected cave, so there is a way to every cell.
 *
 * @param c cave full of rock
 * @param r chance
 * @return none
 */
static void tunnel(cave_t *c, rng_t *r) {
  cell_t at = {CAVE_COLS / 2, CAVE_ROWS / 2};
  for (int dug = 0; dug < FLOOR; at = stagger(r, at)) {
    dug += c->rock[at.y][at.x] == '#';
    c->rock[at.y][at.x] = '.';
  }
}

/**
 * @brief Find a cell of floor with nothing on it
 *
 * @param c cave
 * @param r chance
 * @return cell
 */
static cell_t somewhere(const cave_t *c, rng_t *r) {
  cell_t at = {0, 0};
  while (cave_mark(c, at) != '.') {
    at.x = rng_range(r, 1, CAVE_COLS - 2);
    at.y = rng_range(r, 1, CAVE_ROWS - 2);
  }
  return at;
}

/**
 * @brief Place the player, the way out and the lamps
 *
 * @param c cave with floor
 * @param r chance
 * @param lamps number of lamps
 * @return none
 */
static void furnish(cave_t *c, rng_t *r, int lamps) {
  c->oil = OIL_START;
  c->player = somewhere(c, r), c->out = somewhere(c, r);
  for (int i = 0; i < lamps; ++i)
    c->lamps[i].at = somewhere(c, r), c->lamp_count = i + 1;
}

/**
 * @brief Place the shades away from the player
 *
 * @param c cave with everything else
 * @param r chance
 * @param shades number of shades
 * @return none
 */
static void haunt(cave_t *c, rng_t *r, int shades) {
  static field_t f;
  cave_measure(c, c->player, &f);
  while (c->shade_count < shades) {
    cell_t at = c->shades[c->shade_count] = somewhere(c, r);
    c->shade_count += f.dist[at.y * CAVE_COLS + at.x] >= FAR_AWAY;
  }
}

/**
 * @brief The smaller of two numbers
 *
 * @param a first number
 * @param b second number
 * @return the smaller one
 */
static int least(int a, int b) { return a < b ? a : b; }

/**
 * @brief Dig one cave and let the guide try it
 *
 * @param c cave, replaced
 * @param r chance
 * @param depth level from 1
 * @param shades number of shades
 * @return true when the guide has won
 */
static bool dig_once(cave_t *c, rng_t *r, int depth, int shades) {
  int turns;
  fill(c), tunnel(c, r);
  furnish(c, r, least(depth + 1, LAMPS_MAX)), haunt(c, r, shades);
  return guide_wins(c, &turns);
}

int dig_cave(cave_t *c, unsigned seed, int depth) {
  int tries = 0, shades = least(depth, SHADES_MAX);
  rng_t r;
  rng_seed(&r, seed * 977u + (unsigned)depth);
  while (!dig_once(c, &r, depth, shades - tries++ / PATIENCE))
    ;
  return tries;
}
