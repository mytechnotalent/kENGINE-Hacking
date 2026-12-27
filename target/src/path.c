/**
 * @file path.c
 * @brief The grid path finder
 * @author Kevin Thomas
 * @date 2026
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

#include "path.h"

// Breadth-first queue of cell indices.
static int queue[PATH_MAX];

/**
 * @brief Whether a cell can be entered
 *
 * @param g grid
 * @param x column
 * @param y row
 * @return true when inside and not solid
 */
static bool walkable(const grid_t *g, int x, int y) {
  if (x < 0 || y < 0 || x >= g->width || y >= g->height)
    return false;
  return g->rows[y][x] != '#';
}

/**
 * @brief Whether a grid has cells and fits the distance array
 *
 * @param g grid
 * @return true when every cell has a place
 */
static bool fits(const grid_t *g) {
  return g->width > 0 && g->height > 0 && g->width <= PATH_MAX / g->height;
}

/**
 * @brief Copy the size and mark every cell unreached
 *
 * @param f field
 * @param g grid
 * @return none
 */
static void field_reset(field_t *f, const grid_t *g) {
  bool ok = fits(g);
  f->width = ok ? g->width : 0, f->height = ok ? g->height : 0;
  for (int i = 0; i < f->width * f->height; ++i)
    f->dist[i] = -1;
}

/**
 * @brief Queue one neighbor at a distance
 *
 * @param f field
 * @param g grid
 * @param x column
 * @param y row
 * @param d distance
 * @param tail queue end
 * @return none
 */
static void visit_at(field_t *f, const grid_t *g, int x, int y, int d,
                     int *tail) {
  if (!walkable(g, x, y) || f->dist[y * g->width + x] >= 0)
    return;
  f->dist[y * g->width + x] = d;
  queue[(*tail)++] = y * g->width + x;
}

/**
 * @brief Queue every walkable neighbor of a cell
 *
 * @param f field
 * @param g grid
 * @param i cell index
 * @param tail queue end
 * @return none
 */
static void visit(field_t *f, const grid_t *g, int i, int *tail) {
  int x = i % g->width, y = i / g->width, d = f->dist[i] + 1;
  visit_at(f, g, x + 1, y, d, tail);
  visit_at(f, g, x - 1, y, d, tail);
  visit_at(f, g, x, y + 1, d, tail);
  visit_at(f, g, x, y - 1, d, tail);
}

/**
 * @brief Put the start cell in the queue
 *
 * @param f field
 * @param g grid
 * @param start start cell
 * @param tail queue end
 * @return false when the start is inside a wall
 */
static bool seed(field_t *f, const grid_t *g, cell_t start, int *tail) {
  int i = start.y * g->width + start.x;
  if (!walkable(g, start.x, start.y))
    return false;
  f->dist[i] = 0;
  queue[(*tail)++] = i;
  return true;
}

void path_field(field_t *f, const grid_t *g, cell_t start) {
  field_reset(f, g);
  int head = 0, tail = 0;
  if (!fits(g) || !seed(f, g, start, &tail))
    return;
  while (head < tail)
    visit(f, g, queue[head++], &tail);
}

/**
 * @brief The neighbor above or below with a wanted distance
 *
 * @param f field
 * @param i current cell
 * @param d distance wanted
 * @return neighbor index
 */
static int next_vertical(const field_t *f, int i, int d) {
  if (i / f->width > 0 && f->dist[i - f->width] == d)
    return i - f->width;
  return i + f->width;
}

/**
 * @brief The neighbor with a wanted distance
 *
 * @param f field
 * @param i current cell
 * @param d distance wanted
 * @return neighbor index
 */
static int next_cell(const field_t *f, int i, int d) {
  int x = i % f->width;
  if (x > 0 && f->dist[i - 1] == d)
    return i - 1;
  if (x + 1 < f->width && f->dist[i + 1] == d)
    return i + 1;
  return next_vertical(f, i, d);
}

/**
 * @brief Length of the path to a goal, 0 when invalid
 *
 * @param f field
 * @param goal goal cell
 * @param max capacity
 * @return cells including both ends
 */
static int route_len(const field_t *f, cell_t goal, int max) {
  if (goal.x < 0 || goal.y < 0 || goal.x >= f->width || goal.y >= f->height)
    return 0;
  int d = f->dist[goal.y * f->width + goal.x];
  return d >= 0 && d < max ? d + 1 : 0;
}

/**
 * @brief Turn an index back into a column and a row
 *
 * @param f field
 * @param i cell index
 * @return cell
 */
static cell_t cell_at(const field_t *f, int i) {
  return (cell_t){i % f->width, i / f->width};
}

int path_route(const field_t *f, cell_t goal, cell_t *out, int max) {
  int n = route_len(f, goal, max);
  int i = goal.y * f->width + goal.x;
  for (int k = n - 1; k >= 0; --k)
    out[k] = cell_at(f, i), i = next_cell(f, i, k - 1);
  return n;
}
