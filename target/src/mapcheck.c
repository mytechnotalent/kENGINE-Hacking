/**
 * @file mapcheck.c
 * @brief Checks a map before anybody plays it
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

#include "mapcheck.h"
#include "reach.h"
#include "sim.h"
#include "special.h"
#include <ctype.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>

// Longest side of a map, because enemies find their way on 64 by 64 cells.
#define SIDE_MAX 64
// Highest and lowest floor or ceiling in units.
#define HEIGHT_MAX 64.0f
// Number of pictures in assets/tiles.png.
#define PICTURES 16

// Map that is being checked, and the place for the explanation.
static level_t level;
static char *reason;

/**
 * @brief Replace every letter that could confuse a terminal
 *
 * @param text text that may contain names from the file
 * @return none
 */
static void clean(char *text) {
  for (; *text != '\0'; ++text)
    *text = isprint((unsigned char)*text) ? *text : '?';
}

/**
 * @brief Write down a problem
 *
 * @param format text as for printf
 * @param ... values
 * @return false, so that a check can end with it
 */
static bool fail(const char *format, ...) {
  va_list args;
  va_start(args, format);
  vsnprintf(reason, MAPCHECK_TEXT, format, args);
  va_end(args), clean(reason);
  return false;
}

/**
 * @brief The map is not too large and nothing in it was left out
 *
 * @param m map
 * @return true when all is well
 */
static bool check_size(const tiled_map_t *m) {
  if (m->width > SIDE_MAX || m->height > SIDE_MAX)
    return fail("%d by %d cells, at most 64 by 64", m->width, m->height);
  return m->dropped == 0 ||
         fail("%d objects have no type or are too many", m->dropped);
}

/**
 * @brief Every sector has its floor below its ceiling, at a sensible height
 *
 * @param m map
 * @return true when all is well
 */
static bool check_sectors(const tiled_map_t *m) {
  for (int i = 1; i < m->def_count; ++i) {
    float low = m->defs[i].floor, high = m->defs[i].ceil;
    if (low < -HEIGHT_MAX || high > HEIGHT_MAX || high < low)
      return fail("sector %d: floor %g and ceiling %g", i, low, high);
  }
  return true;
}

/**
 * @brief Every cell of a layer uses a picture that exists
 *
 * @param m map
 * @param layer walls, floors or ceilings
 * @return true when all is well
 */
static bool check_pictures(const tiled_map_t *m, const int *layer) {
  int w = m->width;
  for (int i = 0; i < w * m->height; ++i)
    if (layer[i] < 1 || layer[i] > PICTURES)
      return fail("cell %d,%d: there is no picture %d", i % w, i / w, layer[i]);
  return true;
}

/**
 * @brief Whether the player can stand in the middle of a cell
 *
 * @param at any point of the cell
 * @return true when there is a floor and enough room
 */
static bool standing(Vector2 at) {
  Vector2 p = {floorf(at.x) + 0.5f, floorf(at.y) + 0.5f};
  float z = level_floor(&level, p, PLAYER_RADIUS);
  return level_fits(&level, p, z, PLAYER_RADIUS, PLAYER_HEIGHT);
}

/**
 * @brief The player can stand where the level begins
 *
 * @param m map
 * @return true when all is well
 */
static bool check_start(const tiled_map_t *m) {
  int x = (int)m->spawn.x, y = (int)m->spawn.y;
  return standing(m->spawn) ||
         fail("player_start at %d,%d: no room to stand", x, y);
}

/**
 * @brief A thing is known and stands on a floor
 *
 * @param t thing
 * @return true when all is well
 */
static bool check_thing(const thing_t *t) {
  sectormap_t v = level_view(&level);
  if (kind_find(t->type) == K_NONE)
    return fail("thing at %d,%d: unknown type %s", t->x, t->y, t->type);
  return sector_id(&v, t->x, t->y) != 0 ||
         fail("%s at %d,%d: not on a floor", t->type, t->x, t->y);
}

/**
 * @brief Whether a point is inside the map or on its edge
 *
 * @param p point
 * @return true inside
 */
static bool inside(Vector2 p) {
  return p.x >= 0.0f && p.y >= 0.0f && p.x <= (float)level.map.width &&
         p.y <= (float)level.map.height;
}

/**
 * @brief Whether a line acts on a sector
 *
 * @param special what the line does
 * @return true for doors, lifts and teleporters
 */
static bool needs_tag(int special) {
  return special != SP_NONE && special != SP_EXIT && special != SP_SECRET;
}

/**
 * @brief A line that needs a sector finds one, a teleporter finds room
 *
 * @param n number of the line, from 1
 * @param l line
 * @return true when all is well
 */
static bool check_tag(int n, const linedef_t *l) {
  Vector2 to;
  bool found = level_tag_center(&level, l->tag, &to);
  if (needs_tag(l->special) && !found)
    return fail("line %d: no sector has the tag %d", n, l->tag);
  bool room = l->special != SP_TELEPORT || standing(to);
  return room || fail("line %d: no room to land", n);
}

/**
 * @brief A line lies on the map and does something we know
 *
 * @param n number of the line, from 1
 * @param l line
 * @return true when all is well
 */
static bool check_line(int n, const linedef_t *l) {
  if (!inside(l->a) || !inside(l->b))
    return fail("line %d: not on the map", n);
  if (l->special < SP_NONE || l->special > SP_TELEPORT)
    return fail("line %d: unknown special %d", n, l->special);
  return check_tag(n, l);
}

/**
 * @brief Every thing and every line is fine
 *
 * @param m map
 * @return true when all is well
 */
static bool check_objects(const tiled_map_t *m) {
  bool ok = true;
  for (int i = 0; ok && i < m->thing_count; ++i)
    ok = check_thing(&m->things[i]);
  for (int i = 0; ok && i < m->line_count; ++i)
    ok = check_line(i + 1, &m->lines[i]);
  return ok;
}

/**
 * @brief The cells of the map make sense
 *
 * @param m map
 * @return true when all is well
 */
static bool check_cells(const tiled_map_t *m) {
  return check_size(m) && check_sectors(m) && check_pictures(m, m->walls) &&
         check_pictures(m, m->floors) && check_pictures(m, m->ceilings);
}

bool mapcheck_file(const char *path, char *why) {
  const tiled_map_t *m = &level.map;
  reason = why, why[0] = '\0';
  if (!level_load(&level, path))
    return fail("%s", tiled_error_name(m->error));
  return check_cells(m) && check_start(m) && check_objects(m) &&
         (reach_exit(&level) || fail("no way from the start to an exit"));
}
