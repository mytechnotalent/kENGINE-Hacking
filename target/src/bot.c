/**
 * @file bot.c
 * @brief A bot that plays with the same commands as a person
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

#include "bot.h"
#include "raymath.h"
#include "special.h"
#include <math.h>
#include <stddef.h>

// Fastest turn per step in radians, about four radians per second.
#define TURN_MAX 0.07f
// Aim error that still counts as on target, in radians.
#define AIM_OK 0.05f
// Steps between two decisions about where to walk.
#define THINK_TICKS 10
// Height of an enemy's chest above its feet.
#define CHEST 0.9f

// Neighbor steps.
static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};
// Queue of cells for the search.
static int queue[MAP_MAX];

/**
 * @brief First line action that works on a sector tag
 *
 * @param s simulation
 * @param tag sector tag
 * @return special, SP_NONE for tag 0 or no line
 */
static int action_for(const sim_t *s, int tag) {
  for (int i = 0; tag != 0 && i < s->level.map.line_count; ++i)
    if (s->level.map.lines[i].tag == tag &&
        s->level.map.lines[i].special != SP_TELEPORT)
      return s->level.map.lines[i].special;
  return SP_NONE;
}

/**
 * @brief Whether the player holds what a door asks for
 *
 * @param s simulation
 * @param special line action
 * @return false only for a locked door without its key
 */
static bool unlocked(const sim_t *s, int special) {
  int key = special - SP_DOOR_RED;
  return key < 0 || key > 2 || s->player.keys[key];
}

/**
 * @brief Whether the bot can get from one cell to the next
 *
 * @param s simulation
 * @param a cell index
 * @param b neighbor cell index
 * @return true when doors, keys, steps and lifts allow it
 */
static bool passable(const sim_t *s, int a, int b) {
  const tiled_map_t *m = &s->level.map;
  sector_def_t x = m->defs[m->cells[a]], y = m->defs[m->cells[b]];
  int do_a = action_for(s, x.tag), do_b = action_for(s, y.tag);
  bool lift = do_a == SP_LIFT || do_b == SP_LIFT;
  return m->cells[b] != 0 && unlocked(s, do_b) &&
         (lift || y.floor - x.floor <= STEP_UP);
}

/**
 * @brief Reach the free neighbors of one cell
 *
 * @param b bot
 * @param s simulation
 * @param c cell index
 * @param tail end of the queue, updated
 * @return none
 */
static void spread(bot_t *b, const sim_t *s, int c, int *tail) {
  int w = s->level.map.width, n = w * s->level.map.height;
  for (int d = 0; d < 4; ++d) {
    int to = c + DIRS[d][0] + DIRS[d][1] * w;
    if (to >= 0 && to < n && b->dist[to] < 0 && passable(s, c, to))
      b->dist[to] = b->dist[c] + 1, b->from[to] = c, queue[(*tail)++] = to;
  }
}

/**
 * @brief Cell index of a point
 *
 * @param s simulation
 * @param p point
 * @return cell index
 */
static int cell_of(const sim_t *s, Vector2 p) {
  return (int)p.y * s->level.map.width + (int)p.x;
}

/**
 * @brief Measure the way to every cell
 *
 * @param b bot
 * @param s simulation
 * @return none
 */
static void explore(bot_t *b, const sim_t *s) {
  int head = 0, tail = 1, start = cell_of(s, s->player.pos);
  for (int i = 0; i < MAP_MAX; ++i)
    b->dist[i] = -1;
  b->dist[start] = 0, queue[0] = start, b->target = -1, b->ready = true;
  while (head < tail)
    spread(b, s, queue[head++], &tail);
}

/**
 * @brief Whether a medkit or armor would help now
 *
 * @param h health
 * @param k item kind
 * @return true when it is worth the walk, false for any other kind
 */
static bool hurting(const health_t *h, kind_t k) {
  if (k == K_MEDKIT)
    return h->hp < HEALTH_MAX - 20.0f;
  return k == K_ARMOR && h->armor < ARMOR_MAX;
}

/**
 * @brief Whether an item would help now
 *
 * @param p player
 * @param k item kind
 * @return true when it is worth the walk
 */
static bool wanted(const player_t *p, kind_t k) {
  if (k >= K_SHOTGUN && k <= K_LAUNCHER)
    return !p->owned[WEAPON_SHOTGUN + k - K_SHOTGUN];
  if (k >= K_BULLETS && k <= K_ROCKETS)
    return p->ammo[k - K_BULLETS] < AMMO_MAX[k - K_BULLETS];
  return k <= K_ARMOR ? hurting(&p->health, k) : kind_is_item(k);
}

/**
 * @brief Walk to a cell when it is closer than the target so far
 *
 * @param b bot
 * @param cell cell index
 * @return none
 */
static void offer(bot_t *b, int cell) {
  if (b->dist[cell] >= 0 &&
      (b->target < 0 || b->dist[cell] < b->dist[b->target]))
    b->target = cell;
}

/**
 * @brief Offer every wanted item, or every living enemy
 *
 * @param b bot
 * @param s simulation
 * @param items true for items, false for enemies
 * @return none
 */
static void offer_things(bot_t *b, const sim_t *s, bool items) {
  for (const ent_t *e = s->ents; e < s->ents + ENT_MAX; ++e)
    if (items ? wanted(&s->player, e->kind)
              : kind_is_enemy(e->kind) && !e->dead)
      offer(b, cell_of(s, e->pos));
}

/**
 * @brief Offer the cells with lines of one action
 *
 * @param b bot
 * @param s simulation
 * @param special line action
 * @return none
 */
static void offer_lines(bot_t *b, const sim_t *s, int special) {
  for (int i = 0; i < s->level.map.line_count; ++i) {
    linedef_t l = s->level.map.lines[i];
    if (l.special == special)
      offer(b, cell_of(s, Vector2Lerp(l.a, l.b, 0.5f)));
  }
}

/**
 * @brief Choose where to walk: items, enemies, exit, teleporter
 *
 * @param b bot
 * @param s simulation
 * @return none
 */
static void choose(bot_t *b, const sim_t *s) {
  offer_things(b, s, true);
  if (b->target < 0)
    offer_things(b, s, false);
  if (b->target < 0)
    offer_lines(b, s, SP_EXIT), offer_lines(b, s, SP_TELEPORT);
}

/**
 * @brief Distance from the player to a thing on the map
 *
 * @param s simulation
 * @param e thing
 * @return distance
 */
static float range_to(const sim_t *s, const ent_t *e) {
  return Vector2Distance(e->pos, s->player.pos);
}

/**
 * @brief Whether a thing is a living enemy with nothing in between
 *
 * @param s simulation
 * @param e thing
 * @return true when the bot can shoot at it
 */
static bool in_sight(const sim_t *s, const ent_t *e) {
  Vector3 chest = {e->pos.x, e->z + CHEST, e->pos.y};
  return kind_is_enemy(e->kind) && !e->dead &&
         level_sees(&s->level, sim_eye(s), chest);
}

/**
 * @brief Nearest living enemy in plain sight
 *
 * @param s simulation
 * @return enemy, or NULL
 */
static const ent_t *threat(const sim_t *s) {
  const ent_t *best = NULL;
  for (const ent_t *e = s->ents; e < s->ents + ENT_MAX; ++e)
    if (in_sight(s, e) && (best == NULL || range_to(s, e) < range_to(s, best)))
      best = e;
  return best;
}

/**
 * @brief Shortest signed turn from one angle to another
 *
 * @param from angle in radians
 * @param to angle in radians
 * @return turn between -PI and PI
 */
static float turn_to(float from, float to) {
  return remainderf(to - from, 2.0f * PI);
}

/**
 * @brief Turn toward a point as fast as allowed
 *
 * @param s simulation
 * @param c command to fill
 * @param at point, y is height
 * @return angle that was missing before the turn
 */
static float face(const sim_t *s, cmd_t *c, Vector3 at) {
  Vector3 d = Vector3Subtract(at, sim_eye(s));
  float yaw = turn_to(s->player.yaw, atan2f(d.x, -d.z));
  float pitch = atan2f(d.y, hypotf(d.x, d.z)) - s->player.pitch;
  c->turn = Clamp(yaw, -TURN_MAX, TURN_MAX);
  c->tilt = Clamp(pitch, -TURN_MAX, TURN_MAX);
  return fmaxf(fabsf(yaw), fabsf(pitch));
}

/**
 * @brief Walk toward a point, whatever the view direction
 *
 * @param s simulation
 * @param c command to fill
 * @param to point on the map
 * @return none
 */
static void walk_to(const sim_t *s, cmd_t *c, Vector2 to) {
  Vector2 d = Vector2Subtract(to, s->player.pos);
  float slow = fminf(1.0f, Vector2Length(d) / 0.08f);
  d = Vector2Rotate(Vector2Scale(Vector2Normalize(d), slow), -s->player.yaw);
  c->strafe = d.x, c->forward = -d.y;
}

/**
 * @brief Pick a weapon for a distance
 *
 * @param p player
 * @param k enemy kind
 * @param d distance in units
 * @return weapon number from 1
 */
static int weapon_for(const player_t *p, kind_t k, float d) {
  bool big = k == K_BOSS || k == K_BRUTE || k == K_WARLOCK;
  if (big && p->owned[WEAPON_LAUNCHER] && p->ammo[AMMO_ROCKETS] > 0 && d > 3)
    return WEAPON_LAUNCHER + 1;
  if (p->owned[WEAPON_SHOTGUN] && p->ammo[AMMO_SHELLS] > 0 && d < 8)
    return WEAPON_SHOTGUN + 1;
  return p->owned[WEAPON_CHAINGUN] ? WEAPON_CHAINGUN + 1 : WEAPON_PISTOL + 1;
}

/**
 * @brief Aim at an enemy, fire, and step from side to side
 *
 * @param s simulation
 * @param c command to fill
 * @param e enemy
 * @return none
 */
static void fight(const sim_t *s, cmd_t *c, const ent_t *e) {
  Vector3 at = {e->pos.x, e->z + KINDS[e->kind].height * 0.6f, e->pos.y};
  float d = range_to(s, e);
  c->weapon = weapon_for(&s->player, e->kind, d);
  c->fire = face(s, c, at) < AIM_OK + 0.2f / fmaxf(d, 1.0f);
  c->strafe = s->tick / 45 % 2 == 0 ? 1.0f : -1.0f;
  c->forward = d < 4.0f ? -0.7f : 0.0f;
}

/**
 * @brief First cell on the way to the target
 *
 * @param b bot
 * @param here cell of the player
 * @return cell index
 */
static int next_step(const bot_t *b, int here) {
  int c = b->target < 0 ? here : b->target;
  while (c != here && b->from[c] != here)
    c = b->from[c];
  return c;
}

/**
 * @brief Walk one step along the way, using doors and lifts
 *
 * @param b bot
 * @param s simulation
 * @param c command to fill
 * @return none
 */
static void travel(const bot_t *b, const sim_t *s, cmd_t *c) {
  int w = s->level.map.width, n = next_step(b, cell_of(s, s->player.pos));
  Vector2 to = {(float)(n % w) + 0.5f, (float)(n / w) + 0.5f};
  Vector3 at = {to.x, sim_eye(s).y, to.y};
  bool open = level_fits(&s->level, to, s->player.z, 0.3f, PLAYER_HEIGHT);
  walk_to(s, c, to);
  c->use = face(s, c, at) < 0.2f && !open && s->tick % 20 == 0;
}

/**
 * @brief Whether it is time to look for a new target
 *
 * @param b bot
 * @param s simulation
 * @return true at first, every THINK_TICKS steps, and in every new cell
 */
static bool stale(const bot_t *b, const sim_t *s) {
  return !b->ready || s->tick % THINK_TICKS == 0 ||
         b->dist[cell_of(s, s->player.pos)] != 0;
}

cmd_t bot_think(bot_t *b, const sim_t *s) {
  cmd_t c = {0};
  if (stale(b, s))
    explore(b, s), choose(b, s);
  threat(s) != NULL ? fight(s, &c, threat(s)) : travel(b, s, &c);
  return c;
}
