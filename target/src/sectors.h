/**
 * @file sectors.h
 * @brief Header for the sector height model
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
 * FROM, CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS
 * IN THE SOFTWARE.
 */

#ifndef SECTORS_H
#define SECTORS_H

#include "raylib.h"
#include <stdbool.h>

/**
 * @brief One sector's heights
 */
typedef struct {
  float floor; // Floor height.
  float ceil;  // Ceiling height.
} sector_t;

/**
 * @brief A grid of sector ids with their definitions
 */
typedef struct {
  int width, height;    // Grid size.
  const int *cells;     // Row-major sector id, 0 solid.
  const sector_t *defs; // Sector table, index 0 unused.
  int count;            // Entries in defs.
} sectormap_t;

/**
 * @brief Kinds of wall span
 */
typedef enum {
  SPAN_NONE,  // Nothing to draw.
  SPAN_FLOOR, // Step between two floors.
  SPAN_CEIL,  // Step between two ceilings.
  SPAN_WALL,  // Full wall against a solid.
} span_kind_t;

/**
 * @brief A vertical wall piece
 */
typedef struct {
  float bottom;     // Lower height.
  float top;        // Upper height.
  span_kind_t kind; // What it is.
} span_t;

/**
 * @brief Sector id at a cell, 0 outside
 *
 * @param m map
 * @param x column
 * @param y row
 * @return id
 */
int sector_id(const sectormap_t *m, int x, int y);

/**
 * @brief Heights of a sector, zeros for an invalid id
 *
 * @param m map
 * @param id sector id
 * @return heights
 */
sector_t sector_get(const sectormap_t *m, int id);

/**
 * @brief Lower wall span between a cell and its neighbor
 *
 * A floor step, or the full wall when the neighbor is solid.
 *
 * @param m map
 * @param x column
 * @param y row
 * @param dx neighbor step x
 * @param dy neighbor step y
 * @return span
 */
span_t sector_lower(const sectormap_t *m, int x, int y, int dx, int dy);

/**
 * @brief Upper wall span between a cell and its neighbor
 *
 * A ceiling step when both sides are open.
 *
 * @param m map
 * @param x column
 * @param y row
 * @param dx neighbor step x
 * @param dy neighbor step y
 * @return span
 */
span_t sector_upper(const sectormap_t *m, int x, int y, int dx, int dy);

/**
 * @brief Whether somebody can walk from one sector into another
 *
 * @param m sector map
 * @param from sector id being left
 * @param to sector id being entered
 * @param step highest floor difference that can be climbed
 * @param head room needed between floor and ceiling
 * @return false for solid cells, tall ledges and openings that are too low
 */
bool sector_can_enter(const sectormap_t *m, int from, int to, float step,
                      float head);

/**
 * @brief Height of the eyes in a sector, lowered under a low ceiling
 *
 * @param s sector
 * @param eye eye height when standing upright
 * @param gap space to keep under the ceiling
 * @return world height of the eyes
 */
float sector_eye(sector_t s, float eye, float gap);

/**
 * @brief Sector id under a position
 *
 * @param m sector map
 * @param p position in map units, y is depth
 * @return sector id, 0 in solid cells and outside
 */
int sector_at(const sectormap_t *m, Vector2 p);

/**
 * @brief Move along both axes, one after the other, and stop at obstacles
 *
 * @param m sector map
 * @param p start position
 * @param move wanted movement
 * @param step highest floor difference that can be climbed
 * @param head room needed between floor and ceiling
 * @return new position
 */
Vector2 sector_slide(const sectormap_t *m, Vector2 p, Vector2 move, float step,
                     float head);

#endif // SECTORS_H
