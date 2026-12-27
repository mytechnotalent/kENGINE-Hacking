/**
 * @file mover.c
 * @brief Doors and lifts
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

#include "mover.h"
#include <math.h>

// Neighbor steps.
static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

/**
 * @brief Better of a height and the rest height of one sector
 *
 * @param l level
 * @param id sector id, 0 for a wall
 * @param lift true prefers the lower floor, false the higher ceiling
 * @param best best height so far
 * @return updated height
 */
static float better(const level_t *l, int id, bool lift, float best) {
  if (id == 0)
    return best;
  return lift ? fminf(best, l->map.defs[id].floor)
              : fmaxf(best, l->map.defs[id].ceil);
}

/**
 * @brief Best height next to one cell
 *
 * @param l level
 * @param cell cell index
 * @param lift true finds the lowest floor, false the highest ceiling
 * @param best best height so far
 * @return updated height
 */
static float beside(const level_t *l, int cell, bool lift, float best) {
  sectormap_t v = level_view(l);
  int x = cell % v.width, y = cell / v.width;
  for (int d = 0; d < 4; ++d)
    best = better(l, sector_id(&v, x + DIRS[d][0], y + DIRS[d][1]), lift, best);
  return best;
}

/**
 * @brief Height a sector moves to
 *
 * @param l level
 * @param id sector id
 * @param lift true for a lift
 * @return goal height, the rest height when it has no neighbors
 */
static float goal_of(const level_t *l, int id, bool lift) {
  float best = lift ? l->map.defs[id].floor : l->map.defs[id].ceil;
  for (int i = 0; i < l->map.width * l->map.height; ++i)
    if (l->map.cells[i] == id)
      best = beside(l, i, lift, best);
  return best;
}

/**
 * @brief Start one sector
 *
 * @param l level
 * @param id sector id
 * @param lift true for a lift
 * @return true when it was at rest and now moves
 */
static bool start_one(level_t *l, int id, bool lift) {
  if (l->movers[id].state == MOVE_BACK && !lift)
    return l->movers[id].state = MOVE_AWAY, true;
  if (l->movers[id].state != MOVE_NONE)
    return false;
  l->movers[id] = (mover_t){MOVE_AWAY, lift, goal_of(l, id, lift), 0.0f};
  return true;
}

bool mover_start(level_t *l, int tag, bool lift) {
  bool any = false;
  for (int id = 1; tag != 0 && id < l->map.def_count; ++id)
    if (l->map.defs[id].tag == tag)
      any |= start_one(l, id, lift);
  return any;
}

/**
 * @brief Move a height toward a goal
 *
 * @param h height, updated
 * @param goal wanted height
 * @param step largest change
 * @return true on arrival
 */
static bool approach(float *h, float goal, float step) {
  float d = goal - *h;
  *h = fabsf(d) <= step ? goal : *h + copysignf(step, d);
  return *h == goal;
}

/**
 * @brief Height a moving sector returns to
 *
 * @param l level
 * @param id sector id
 * @return floor of a lift, ceiling of a door
 */
static float rest_of(const level_t *l, int id) {
  return l->movers[id].lift ? l->map.defs[id].floor : l->map.defs[id].ceil;
}

/**
 * @brief Move one sector by one step
 *
 * @param l level
 * @param id sector id
 * @param dt seconds
 * @return none
 */
static void travel(level_t *l, int id, float dt) {
  mover_t *m = &l->movers[id];
  bool away = m->state == MOVE_AWAY;
  float *h = m->lift ? &l->live[id].floor : &l->live[id].ceil;
  float step = (m->lift ? LIFT_SPEED : DOOR_SPEED) * dt;
  if (approach(h, away ? m->goal : rest_of(l, id), step))
    m->state = away ? MOVE_WAIT : MOVE_NONE, m->wait = MOVER_WAIT;
}

/**
 * @brief Count down the pause of one sector
 *
 * @param m mover
 * @param dt seconds
 * @return none
 */
static void hold(mover_t *m, float dt) {
  m->wait -= dt;
  if (m->wait <= 0.0f)
    m->state = MOVE_BACK;
}

/**
 * @brief Open a closing door again when a body is in the way
 *
 * @param m mover
 * @param busy true when a body touches the sector
 * @return none
 */
static void reopen(mover_t *m, bool busy) {
  if (busy && !m->lift && m->state == MOVE_BACK)
    m->state = MOVE_AWAY;
}

/**
 * @brief Wait or move, depending on the state of one sector
 *
 * @param l level
 * @param id sector id
 * @param dt seconds
 * @return none
 */
static void advance(level_t *l, int id, float dt) {
  if (l->movers[id].state == MOVE_WAIT)
    hold(&l->movers[id], dt);
  else if (l->movers[id].state != MOVE_NONE)
    travel(l, id, dt);
}

void mover_tick(level_t *l, const bool busy[DEF_MAX], float dt) {
  for (int id = 1; id < l->map.def_count; ++id) {
    reopen(&l->movers[id], busy[id]);
    advance(l, id, dt);
  }
}
