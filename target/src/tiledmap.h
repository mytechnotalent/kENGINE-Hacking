/**
 * @file tiledmap.h
 * @brief Header for the Tiled map loader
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
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
 * DEALINGS IN THE SOFTWARE.
 */

#ifndef TILEDMAP_H
#define TILEDMAP_H

#include "raylib.h"
#include <stdbool.h>

// Schema version this loader understands.
#define MAP_SCHEMA 1
// Maximum cells.
#define MAP_MAX 4096
// Maximum named things.
#define THING_MAX 256
// Maximum name length including the terminator.
#define THING_NAME 32
// Maximum sector definitions.
#define DEF_MAX 64
// Maximum linedefs.
#define LINEDEF_MAX 128

/**
 * @brief Why a load failed, in the order the checks run
 */
typedef enum {
  TILED_OK,     // The map is complete.
  TILED_JSON,   // The text is empty, not JSON, or too large to parse.
  TILED_SCHEMA, // schema_version is missing or not MAP_SCHEMA.
  TILED_SIZE,   // The size is missing or needs more than MAP_MAX cells.
  TILED_LAYER,  // A tile layer is missing or has bad data.
  TILED_SECTOR, // A cell uses a sector with no definition.
  TILED_SPAWN,  // There is no player_start thing.
} tiled_error_t;

/**
 * @brief Heights and tag of one sector
 */
typedef struct {
  float floor; // Floor height.
  float ceil;  // Ceiling height.
  int tag;     // Group number for linedefs, 0 for none.
} sector_def_t;

/**
 * @brief One named object from the things layer
 */
typedef struct {
  int x, y;              // Cell.
  char type[THING_NAME]; // Copied type name.
} thing_t;

/**
 * @brief One line from the linedefs layer
 */
typedef struct {
  Vector2 a, b; // End points in cells.
  int special;  // What crossing or using the line does, 0 for nothing.
  int tag;      // Sectors the line acts on, 0 for none.
} linedef_t;

/**
 * @brief Everything loaded from one Tiled map
 */
typedef struct {
  tiled_error_t error;          // Result of the last load.
  int width, height;            // Grid size.
  float tile;                   // Tile size in pixels.
  int cells[MAP_MAX];           // Sector ids from the sectors layer.
  int walls[MAP_MAX];           // Wall tile ids, 0 for the default.
  int floors[MAP_MAX];          // Floor tile ids, 0 for the default.
  int ceilings[MAP_MAX];        // Ceiling tile ids, 0 for the default.
  sector_def_t defs[DEF_MAX];   // Definitions by id.
  bool defined[DEF_MAX];        // Which ids have a definition.
  int def_count;                // Highest defined id plus one.
  thing_t things[THING_MAX];    // Named things.
  int thing_count;              // Things stored.
  linedef_t lines[LINEDEF_MAX]; // Lines with their actions.
  int line_count;               // Lines stored.
  int dropped;                  // Objects that did not fit.
  Vector2 spawn;                // Player start cell.
  bool has_spawn;               // Spawn found.
} tiled_map_t;

/**
 * @brief Parse and check a Tiled map
 *
 * Requires schema_version, the four tile layers, a definition for every
 * nonzero sector cell and a player_start thing. The linedefs layer is
 * optional. After an error up to TILED_LAYER the size is 0, so no cell of a
 * half-read map can be used.
 *
 * @param m map, reset first
 * @param json map text, not needed after the call
 * @return true on success, m->error says why not
 */
bool tiled_load(tiled_map_t *m, const char *json);

/**
 * @brief Whether a sector id has a definition
 *
 * @param m map
 * @param id sector id
 * @return true when defined, false for 0 and out-of-range ids
 */
bool tiled_defined(const tiled_map_t *m, int id);

/**
 * @brief Short text for a load result
 *
 * @param e load result
 * @return text, "?" when out of range
 */
const char *tiled_error_name(tiled_error_t e);

#endif // TILEDMAP_H
