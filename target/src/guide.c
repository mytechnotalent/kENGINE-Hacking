/**
 * @file guide.c
 * @brief A computer that plays Lantern Cave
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

#include "guide.h"

// Steps to a shade that are too few.
#define DANGER 2
// More steps than any way has.
#define FAR_AWAY 999

// The five choices of a turn, the last one is to wait.
static const cell_t CHOICES[5] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}, {0, 0}};
// Steps from the nearest shade to every cell.
static int threat[CAVE_CELLS];

/**
 * @brief Number of a cell, counted row by row
 *
 * @param at cell
 * @return 0 to CAVE_CELLS - 1
 */
static int index_of(cell_t at) { return at.y * CAVE_COLS + at.x; }

/**
 * @brief Measure how near one shade is to every cell
 *
 * @param c cave
 * @param shade its cell
 * @return none
 */
static void feel(const cave_t *c, cell_t shade) {
  static field_t f;
  cave_measure(c, shade, &f);
  for (int i = 0; i < CAVE_CELLS; ++i)
    if (f.dist[i] >= 0 && f.dist[i] < threat[i])
      threat[i] = f.dist[i];
}

/**
 * @brief What the guide sees on a cell
 *
 * @param c cave
 * @param at cell
 * @return '.' for floor that no shade can reach soon, '#' for all else
 */
static char guide_view(const cave_t *c, cell_t at) {
  bool ok = cave_same(at, c->player) || threat[index_of(at)] > DANGER;
  return cave_open(c, at) && ok ? '.' : '#';
}

/**
 * @brief Whether a cell is a better goal than another one
 *
 * @param f steps from the player
 * @param at cell
 * @param found false when there is no other goal yet
 * @param goal the other goal
 * @return true when it is
 */
static bool nearer(const field_t *f, cell_t at, bool found, cell_t goal) {
  int d = f->dist[index_of(at)];
  return d > 0 && (!found || d < f->dist[index_of(goal)]);
}

/**
 * @brief Find the nearest place worth going to
 *
 * @param c cave
 * @param f steps from the player
 * @param goal receives a dark lamp, or the way out when all are lit
 * @return true when there is a safe way
 */
static bool choose(const cave_t *c, const field_t *f, cell_t *goal) {
  bool found = cave_left(c) == 0 && nearer(f, c->out, false, c->out);
  *goal = c->out;
  for (int i = 0; i < c->lamp_count; ++i)
    if (!c->lamps[i].lit && nearer(f, c->lamps[i].at, found, *goal))
      found = true, *goal = c->lamps[i].at;
  return found;
}

/**
 * @brief Steps between the player and the shades after one choice
 *
 * @param c cave
 * @param step choice
 * @return steps, -1 when there is rock
 */
static int safety(const cave_t *c, cell_t step) {
  cell_t to = {c->player.x + step.x, c->player.y + step.y};
  return cave_open(c, to) ? threat[index_of(to)] : -1;
}

/**
 * @brief Step to the neighbor that is farthest from every shade
 *
 * @param c cave
 * @return step
 */
static cell_t flee(const cave_t *c) {
  cell_t best = CHOICES[4];
  for (int i = 0; i < 4; ++i)
    if (safety(c, CHOICES[i]) > safety(c, best))
      best = CHOICES[i];
  return best;
}

/**
 * @brief Measure how near the shades are to every cell
 *
 * @param c cave
 * @return none
 */
static void feel_all(const cave_t *c) {
  for (int i = 0; i < CAVE_CELLS; ++i)
    threat[i] = FAR_AWAY;
  for (int i = 0; i < c->shade_count; ++i)
    feel(c, c->shades[i]);
}

/**
 * @brief First step on the way to a goal
 *
 * @param c cave
 * @param f steps from the player
 * @param goal cell that can be reached
 * @return step
 */
static cell_t toward(const cave_t *c, const field_t *f, cell_t goal) {
  static cell_t way[CAVE_CELLS];
  path_route(f, goal, way, CAVE_CELLS);
  return (cell_t){way[1].x - c->player.x, way[1].y - c->player.y};
}

cell_t guide_step(const cave_t *c) {
  static field_t f;
  cell_t goal;
  feel_all(c), cave_field(c, guide_view, c->player, &f);
  return choose(c, &f, &goal) ? toward(c, &f, goal) : flee(c);
}

bool guide_wins(const cave_t *c, int *turns) {
  cave_t copy = *c;
  cell_t step = guide_step(&copy);
  while (cave_step(&copy, step.x, step.y))
    step = guide_step(&copy);
  *turns = copy.turn;
  return copy.end == CAVE_WON;
}
