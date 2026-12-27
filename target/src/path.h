/**
 * @file path.h
 * @brief Header for the grid path finder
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

#ifndef PATH_H
#define PATH_H

#include <stdbool.h>

// Maximum cells in one grid: 64 by 64, for example.
#define PATH_MAX 4096

/**
 * @brief A grid of cells, '#' solid
 */
typedef struct {
  int width;               // Columns.
  int height;              // Rows.
  const char *const *rows; // Row strings.
} grid_t;

/**
 * @brief One cell coordinate
 */
typedef struct {
  int x; // Column.
  int y; // Row.
} cell_t;

/**
 * @brief Distance field from one start cell
 */
typedef struct {
  int dist[PATH_MAX]; // Steps from start, -1 unreachable.
  int width;          // Columns.
  int height;         // Rows.
} field_t;

/**
 * @brief Flood the distance field from a start cell
 *
 * A grid with more than PATH_MAX cells is refused: the field comes back
 * empty, 0 by 0, and has no route to anywhere.
 *
 * @param f field
 * @param g grid
 * @param start start cell
 * @return none
 */
void path_field(field_t *f, const grid_t *g, cell_t start);

/**
 * @brief Build a shortest path to a goal cell
 *
 * @param f field
 * @param goal goal cell
 * @param out receives the cells from start to goal
 * @param max capacity of out
 * @return number of cells written, 0 when unreachable or too long
 */
int path_route(const field_t *f, cell_t goal, cell_t *out, int max);

#endif // PATH_H
