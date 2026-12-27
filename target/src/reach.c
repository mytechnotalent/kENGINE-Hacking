/**
 * @file reach.c
 * @brief Searches a way from the start to the exit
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

#include "reach.h"
#include "defs.h"
#include "sim.h"
#include "special.h"
#include <math.h>
#include <string.h>

// How far beside a line a cell is looked up, in cells.
#define BESIDE 0.1f

// Neighbor steps.
static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
// Cells that can be reached, and keys that were found on the way.
static bool seen[MAP_MAX];
static bool keys[3];

/**
 * @brief First action of a line on a sector
 *
 * @param l level
 * @param id sector id
 * @return special, SP_NONE when no line moves the sector
 */
static int action_on(const level_t *l, int id) {
  int tag = l->map.defs[id].tag;
  for (int i = 0; tag != 0 && i < l->map.line_count; ++i)
    if (l->map.lines[i].tag == tag && l->map.lines[i].special != SP_TELEPORT)
      return l->map.lines[i].special;
  return SP_NONE;
}

/**
 * @brief Whether a door can be opened with the keys found so far
 *
 * @param special action
 * @return false for a locked door without its key
 */
static bool unlocked(int special) {
  int key = special - SP_DOOR_RED;
  return key < 0 || key > 2 || keys[key];
}

/**
 * @brief Ceiling of a sector as somebody meets it who walks through
 *
 * A door opens as high as the sector next to it.
 *
 * @param l level
 * @param id sector id
 * @param next sector id on the other side
 * @return height
 */
static float open_ceiling(const level_t *l, int id, int next) {
  int s = action_on(l, id);
  bool door = s == SP_DOOR || (s >= SP_DOOR_RED && s <= SP_DOOR_YELLOW);
  return l->live[door ? next : id].ceil;
}

/**
 * @brief Whether a body fits through from one sector to the next
 *
 * @param l level
 * @param a sector id that is left
 * @param b sector id that is entered
 * @return true when an open door, a lift or a low step allows it
 */
static bool passes(const level_t *l, int a, int b) {
  bool lift = action_on(l, a) == SP_LIFT || action_on(l, b) == SP_LIFT;
  float top = fminf(open_ceiling(l, a, b), open_ceiling(l, b, a));
  float from = l->live[a].floor, to = l->live[b].floor;
  bool room = top - fmaxf(from, to) >= PLAYER_HEIGHT;
  return unlocked(action_on(l, b)) && (lift || (to - from <= STEP_UP && room));
}

/**
 * @brief Mark a cell
 *
 * @param cell cell index
 * @return 1 when it is new, 0 otherwise
 */
static int mark(int cell) {
  int fresh = !seen[cell];
  seen[cell] = true;
  return fresh;
}

/**
 * @brief Mark one neighbor when it can be entered
 *
 * @param l level
 * @param from sector id that is left
 * @param x column of the neighbor
 * @param y row of the neighbor
 * @return 1 when it is new, 0 otherwise
 */
static int enter(const level_t *l, int from, int x, int y) {
  sectormap_t v = level_view(l);
  int to = sector_id(&v, x, y);
  return to != 0 && passes(l, from, to) ? mark(y * v.width + x) : 0;
}

/**
 * @brief Mark every neighbor that can be entered from one cell
 *
 * @param l level
 * @param x column
 * @param y row
 * @return number of new cells
 */
static int spread(const level_t *l, int x, int y) {
  int found = 0, here = l->map.cells[y * l->map.width + x];
  for (int d = 0; d < 4; ++d)
    found += enter(l, here, x + DIRS[d][0], y + DIRS[d][1]);
  return found;
}

/**
 * @brief Spread from every cell found so far
 *
 * @param l level
 * @return number of new cells
 */
static int walk(const level_t *l) {
  int found = 0, w = l->map.width;
  for (int i = 0; i < w * l->map.height; ++i)
    found += seen[i] ? spread(l, i % w, i / w) : 0;
  return found;
}

/**
 * @brief Take a thing when it is a new key on a cell found so far
 *
 * @param l level
 * @param t thing
 * @return 1 for a new key, 0 otherwise
 */
static int take(const level_t *l, const thing_t *t) {
  int key = (int)kind_find(t->type) - K_KEY_RED;
  if (key < 0 || key > 2 || keys[key] || !seen[t->y * l->map.width + t->x])
    return 0;
  return keys[key] = true, 1;
}

/**
 * @brief Whether the cell at a point was found
 *
 * @param l level
 * @param x column with its fraction
 * @param y row with its fraction
 * @return false in walls and outside
 */
static bool seen_at(const level_t *l, float x, float y) {
  sectormap_t v = level_view(l);
  int cx = (int)floorf(x), cy = (int)floorf(y);
  return sector_id(&v, cx, cy) != 0 && seen[cy * v.width + cx];
}

/**
 * @brief Whether the player can get to the middle of a line
 *
 * @param l level
 * @param i line
 * @return true when a cell on one of its sides was found
 */
static bool touched(const level_t *l, const linedef_t *i) {
  float x = (i->a.x + i->b.x) / 2.0f, y = (i->a.y + i->b.y) / 2.0f;
  return seen_at(l, x + BESIDE, y) || seen_at(l, x - BESIDE, y) ||
         seen_at(l, x, y + BESIDE) || seen_at(l, x, y - BESIDE);
}

/**
 * @brief Go through a line when it is a teleporter that was found
 *
 * @param l level
 * @param i line
 * @return 1 when it led to a new cell, 0 otherwise
 */
static int jump(const level_t *l, const linedef_t *i) {
  Vector2 to;
  bool ok = i->special == SP_TELEPORT && touched(l, i) &&
            level_tag_center(l, i->tag, &to);
  return ok ? mark((int)to.y * l->map.width + (int)to.x) : 0;
}

/**
 * @brief Walk, take keys and use teleporters once
 *
 * @param l level
 * @return true when something new was found
 */
static bool explore(const level_t *l) {
  int found = walk(l);
  for (int i = 0; i < l->map.thing_count; ++i)
    found += take(l, &l->map.things[i]);
  for (int i = 0; i < l->map.line_count; ++i)
    found += jump(l, &l->map.lines[i]);
  return found > 0;
}

/**
 * @brief Whether an exit is among the cells that were found
 *
 * @param l level
 * @return true when there is one
 */
static bool found_exit(const level_t *l) {
  for (int i = 0; i < l->map.line_count; ++i)
    if (l->map.lines[i].special == SP_EXIT && touched(l, &l->map.lines[i]))
      return true;
  return false;
}

bool reach_exit(const level_t *l) {
  memset(seen, 0, sizeof(seen)), memset(keys, 0, sizeof(keys));
  mark((int)l->map.spawn.y * l->map.width + (int)l->map.spawn.x);
  while (explore(l))
    continue;
  return found_exit(l);
}
