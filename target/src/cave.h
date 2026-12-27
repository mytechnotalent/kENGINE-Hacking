/**
 * @file cave.h
 * @brief Header for the rules of Lantern Cave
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

#ifndef CAVE_H
#define CAVE_H

#include "kengine.h"

// Size of a cave in cells.
#define CAVE_COLS 24
#define CAVE_ROWS 14
#define CAVE_CELLS (CAVE_COLS * CAVE_ROWS)
// Most lamps and most shades in one cave.
#define LAMPS_MAX 6
#define SHADES_MAX 5
// Oil at the start, oil in one lamp, and the most the player can carry.
#define OIL_START 60
#define OIL_LAMP 30
#define OIL_MAX 99

/**
 * @brief Whether a cave goes on
 */
typedef enum {
  CAVE_PLAYING, // The player walks.
  CAVE_WON,     // The way out was reached with every lamp lit.
  CAVE_DARK,    // The oil is used up.
  CAVE_CAUGHT,  // A shade caught the player.
} cave_end_t;

/**
 * @brief One lamp
 */
typedef struct {
  cell_t at; // Its cell.
  bool lit;  // Light keeps the shades away.
} lamp_t;

/**
 * @brief A cave and everything in it
 */
typedef struct {
  char rock[CAVE_ROWS][CAVE_COLS + 1]; // '#' rock, '.' floor.
  cell_t player;                       // Cell of the player.
  cell_t out;                          // The way out.
  lamp_t lamps[LAMPS_MAX];             // Lamps.
  int lamp_count;                      // Lamps used.
  cell_t shades[SHADES_MAX];           // Shades.
  int shade_count;                     // Shades used.
  int oil;                             // Turns until it is dark.
  int turn;                            // Turns played.
  cave_end_t end;                      // Whether the cave goes on.
} cave_t;

/**
 * @brief Says for one cell whether a walk may pass: '.' yes, '#' no
 */
typedef char (*view_fn)(const cave_t *c, cell_t at);

/**
 * @brief Steps from one cell to every other one
 *
 * @param c cave
 * @param view who walks, and what that walker sees as a wall
 * @param from first cell
 * @param f receives the steps, -1 where there is no way
 * @return none
 */
void cave_field(const cave_t *c, view_fn view, cell_t from, field_t *f);

/**
 * @brief Whether a cell is floor
 *
 * @param c cave
 * @param at cell
 * @return false for rock and outside
 */
bool cave_open(const cave_t *c, cell_t at);

/**
 * @brief Whether two cells are the same
 *
 * @param a first cell
 * @param b second cell
 * @return true when they are
 */
bool cave_same(cell_t a, cell_t b);

/**
 * @brief Steps of a shade from one cell to every other one
 *
 * Shades never walk through light.
 *
 * @param c cave
 * @param from cell, in the light nothing can be reached from it
 * @param f receives the steps, -1 where there is no way
 * @return none
 */
void cave_measure(const cave_t *c, cell_t from, field_t *f);

/**
 * @brief Play one turn
 *
 * The player walks one cell or waits, then the shades walk. Rock in the way
 * is no turn. Nothing happens after the end.
 *
 * @param c cave
 * @param dx step to the right, -1 to 1
 * @param dy step down, -1 to 1, only one of both may differ from 0
 * @return true when a turn was played
 */
bool cave_step(cave_t *c, int dx, int dy);

/**
 * @brief Whether a cell is in the light of a lamp
 *
 * @param c cave
 * @param at cell
 * @return true up to one cell beside a lamp that is lit
 */
bool cave_light(const cave_t *c, cell_t at);

/**
 * @brief Number of lamps that are still dark
 *
 * @param c cave
 * @return count
 */
int cave_left(const cave_t *c);

/**
 * @brief Letter for a cell, to print a cave or to choose a picture
 *
 * @param c cave
 * @param at cell
 * @return '#' rock, '.' floor, '+' floor in the light, 'o' dark lamp, 'O' lit
 * lamp, '>' way out, 'S' shade, '@' player
 */
char cave_mark(const cave_t *c, cell_t at);

#endif // CAVE_H
