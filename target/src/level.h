/**
 * @file level.h
 * @brief Header for a loaded level with moving sectors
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

#ifndef LEVEL_H
#define LEVEL_H

#include "raylib.h"
#include "sectors.h"
#include "tiledmap.h"
#include <stdbool.h>

// Highest ledge a body can walk up, in units.
#define STEP_UP 0.55f

/**
 * @brief How a sector is moving
 */
typedef enum {
  MOVE_NONE, // Standing still.
  MOVE_AWAY, // Leaving its rest position.
  MOVE_WAIT, // Holding still before the way back.
  MOVE_BACK, // Returning.
} move_t;

/**
 * @brief Movement of one sector
 */
typedef struct {
  move_t state; // What it does now.
  bool lift;    // True moves the floor, false moves the ceiling.
  float goal;   // Height to reach before waiting.
  float wait;   // Seconds left to hold.
} mover_t;

/**
 * @brief A level ready to play
 */
typedef struct {
  tiled_map_t map;         // The file as loaded, never changed in play.
  sector_t live[DEF_MAX];  // Current heights.
  mover_t movers[DEF_MAX]; // Movement per sector.
} level_t;

/**
 * @brief Load a Tiled map and put every sector at rest
 *
 * @param l level
 * @param path file path
 * @return true on success, l->map.error says why not
 */
bool level_load(level_t *l, const char *path);

/**
 * @brief Current heights as a sector map
 *
 * @param l level, must outlive the view
 * @return view for the sector functions
 */
sectormap_t level_view(const level_t *l);

/**
 * @brief Highest floor under a square body
 *
 * @param l level
 * @param p center
 * @param r half width
 * @return floor height
 */
float level_floor(const level_t *l, Vector2 p, float r);

/**
 * @brief Mark every sector a square body touches
 *
 * @param l level
 * @param p center
 * @param r half width
 * @param marks one flag per sector id, only ever set to true
 * @return none
 */
void level_mark(const level_t *l, Vector2 p, float r, bool marks[DEF_MAX]);

/**
 * @brief Whether a square body can stand at a point
 *
 * @param l level
 * @param p center
 * @param z height of the feet
 * @param r half width
 * @param h body height
 * @return false in walls, above steps and under low ceilings
 */
bool level_fits(const level_t *l, Vector2 p, float z, float r, float h);

/**
 * @brief Move a body along both axes and stop at obstacles
 *
 * @param l level
 * @param p start
 * @param move wanted movement
 * @param z height of the feet
 * @param r half width
 * @param h body height
 * @return new position
 */
Vector2 level_slide(const level_t *l, Vector2 p, Vector2 move, float z, float r,
                    float h);

/**
 * @brief Distance a straight ray travels before it meets the level
 *
 * @param l level
 * @param from start, y is height
 * @param dir unit direction
 * @param max longest distance
 * @return distance, max when nothing is in the way
 */
float level_trace(const level_t *l, Vector3 from, Vector3 dir, float max);

/**
 * @brief Whether nothing solid lies between two points
 *
 * @param l level
 * @param a first point
 * @param b second point
 * @return true when the line is free
 */
bool level_sees(const level_t *l, Vector3 a, Vector3 b);

/**
 * @brief Next line crossed by a movement
 *
 * @param l level
 * @param a start
 * @param b end
 * @param from first line index to test
 * @return line index, or -1
 */
int level_crossed(const level_t *l, Vector2 a, Vector2 b, int from);

/**
 * @brief Center of the first cell of the sector with a tag
 *
 * @param l level
 * @param tag sector tag
 * @param out receives the center
 * @return false when no sector has the tag
 */
bool level_tag_center(const level_t *l, int tag, Vector2 *out);

/**
 * @brief Yaw from the spawn toward the longest free view
 *
 * @param l level
 * @return yaw in radians, 0 looks toward smaller y
 */
float level_start_yaw(const level_t *l);

#endif // LEVEL_H
