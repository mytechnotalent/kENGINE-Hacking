/**
 * @file sane.c
 * @brief Doubts about numbers from a file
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

#include "sane.h"
#include "mover.h"
#include <math.h>
#include <stddef.h>

// Fastest walk. A direction of length 1 can be a little longer by rounding.
#define WALK_LIMIT 1.001f
// Farthest turn in one step in radians, more than ten times around.
#define TURN_LIMIT 100.0f
// Fastest believable body or projectile in units per second.
#define SPEED_MAX 100.0f
// Longest believable pause of a weapon or an enemy in seconds.
#define PAUSE_MAX 10.0f
// How far a thing may sink into the floor or the ceiling by rounding.
#define SLACK 0.001f

/**
 * @brief A question about a level
 */
typedef bool (*rule_fn)(const sim_t *s);

/**
 * @brief A rule and its text
 */
typedef struct {
  const char *text; // What is wrong when the rule is broken.
  rule_fn holds;    // True when all is well.
} rule_t;

bool sane_player(const player_t *p) {
  bool ok = p->weapon >= 0 && p->weapon < WEAPON_COUNT && p->owned[p->weapon];
  for (int i = 0; i < AMMO_COUNT; ++i)
    ok = ok && p->ammo[i] >= 0 && p->ammo[i] <= AMMO_MAX[i];
  return ok && p->health.hp >= 0.0f && p->health.hp <= HEALTH_MAX &&
         p->health.armor >= 0.0f && p->health.armor <= ARMOR_MAX;
}

bool sane_command(const cmd_t *c) {
  return fabsf(c->forward) <= WALK_LIMIT && fabsf(c->strafe) <= WALK_LIMIT &&
         fabsf(c->turn) <= TURN_LIMIT && fabsf(c->tilt) <= TURN_LIMIT &&
         c->weapon >= 0 && c->weapon <= WEAPON_COUNT;
}

/**
 * @brief Whether the player owns only what exists
 *
 * @param s simulation
 * @return true when all is well
 */
static bool player_right(const sim_t *s) {
  return s->tick >= 0 && sane_player(&s->player);
}

/**
 * @brief Whether the player lives; nobody can save after the end
 *
 * @param s simulation
 * @return true when all is well
 */
static bool player_lives(const sim_t *s) {
  return s->player.health.hp > 0.0f && s->player.health.absorb >= 0.0f &&
         s->player.health.absorb <= 1.0f;
}

/**
 * @brief Whether the player falls and waits no longer than possible
 *
 * @param s simulation
 * @return true when all is well
 */
static bool player_calm(const sim_t *s) {
  const player_t *p = &s->player;
  return fabsf(p->vz) <= SPEED_MAX && fabsf(p->pitch) < PI / 2.0f &&
         fabsf(p->yaw) <= 2.0f * PI && p->cooldown >= 0.0f &&
         p->cooldown <= PAUSE_MAX;
}

/**
 * @brief Whether a point lies on the map
 *
 * @param m map
 * @param p point
 * @return true inside
 */
static bool on_map(const tiled_map_t *m, Vector2 p) {
  return p.x >= 0.0f && p.y >= 0.0f && p.x < (float)m->width &&
         p.y < (float)m->height;
}

/**
 * @brief Whether all four corners of a body are over open cells
 *
 * @param s simulation
 * @param p center
 * @return false inside a wall and outside the map
 */
static bool in_open(const sim_t *s, Vector2 p) {
  bool touched[DEF_MAX] = {false};
  if (!on_map(&s->level.map, p))
    return false;
  level_mark(&s->level, p, PLAYER_RADIUS, touched);
  return !touched[0];
}

/**
 * @brief Whether the player is on the map and in no wall
 *
 * @param s simulation
 * @return true when all is well
 */
static bool player_open(const sim_t *s) { return in_open(s, s->player.pos); }

/**
 * @brief Whether the player has room between floor and ceiling
 *
 * @param s simulation
 * @return false when a door or a lift squeezes the body
 */
static bool player_room(const sim_t *s) {
  return level_fits(&s->level, s->player.pos, s->player.z, PLAYER_RADIUS,
                    PLAYER_HEIGHT - SLACK);
}

/**
 * @brief Whether a thing has a kind, a place and a speed that can be
 *
 * @param m map
 * @param e thing
 * @return true when all is well
 */
static bool thing_right(const tiled_map_t *m, const ent_t *e) {
  return e->kind >= K_NONE && e->kind < K_COUNT && on_map(m, e->pos) &&
         fabsf(e->vel.x) <= SPEED_MAX && fabsf(e->vel.y) <= SPEED_MAX &&
         fabsf(e->vel.z) <= SPEED_MAX && e->timer <= PAUSE_MAX &&
         e->wind <= PAUSE_MAX && e->hurt <= PAUSE_MAX;
}

/**
 * @brief Whether every thing can exist
 *
 * @param s simulation
 * @return true when all is well
 */
static bool things_right(const sim_t *s) {
  for (const ent_t *e = s->ents; e < s->ents + ENT_MAX; ++e)
    if (!thing_right(&s->level.map, e))
      return false;
  return true;
}

/**
 * @brief Whether an enemy has a believable health and stands in no wall
 *
 * @param s simulation
 * @param e enemy
 * @return true when all is well
 */
static bool enemy_right(const sim_t *s, const ent_t *e) {
  return e->hp <= KINDS[e->kind].hp && e->dead == (e->hp <= 0.0f) &&
         in_open(s, e->pos);
}

/**
 * @brief Whether every enemy is right
 *
 * @param s simulation
 * @return true when all is well
 */
static bool enemies_right(const sim_t *s) {
  for (const ent_t *e = s->ents; e < s->ents + ENT_MAX; ++e)
    if (kind_is_enemy(e->kind) && !enemy_right(s, e))
      return false;
  return true;
}

/**
 * @brief Whether a height lies between two others, in any order
 *
 * @param h height
 * @param a first end
 * @param b second end
 * @return true from the lower end to the upper one
 */
static bool between(float h, float a, float b) {
  return h >= fminf(a, b) && h <= fmaxf(a, b);
}

/**
 * @brief Whether a sector that moves is on its way
 *
 * @param now its heights
 * @param rest its heights in the map
 * @param m its movement
 * @return true when nothing else about it has changed
 */
static bool moving_right(const sector_t *now, const sector_def_t *rest,
                         const mover_t *m) {
  bool lift = m->lift;
  return rest->tag != 0 && m->wait <= MOVER_WAIT && m->state <= MOVE_BACK &&
         m->state > MOVE_NONE &&
         between(now->floor, rest->floor, lift ? m->goal : rest->floor) &&
         between(now->ceil, rest->ceil, lift ? rest->ceil : m->goal);
}

/**
 * @brief Whether one sector is at rest in its place, or on its way
 *
 * @param l level
 * @param i sector id
 * @return true when all is well
 */
static bool sector_right(const level_t *l, int i) {
  const sector_t *now = &l->live[i];
  const sector_def_t *rest = &l->map.defs[i];
  if (l->movers[i].state != MOVE_NONE)
    return moving_right(now, rest, &l->movers[i]);
  return now->floor == rest->floor && now->ceil == rest->ceil;
}

/**
 * @brief Whether every sector is right
 *
 * @param s simulation
 * @return true when all is well
 */
static bool sectors_right(const sim_t *s) {
  for (int i = 0; i < s->level.map.def_count; ++i)
    if (!sector_right(&s->level, i))
      return false;
  return true;
}

/**
 * @brief Count the things of the level that are still there
 *
 * @param s simulation
 * @param is question about a kind
 * @return items on the floor, or enemies alive
 */
static int left(const sim_t *s, int (*is)(kind_t k)) {
  int n = 0;
  for (const ent_t *e = s->ents; e < s->ents + ENT_MAX; ++e)
    n += is(e->kind) && !e->dead;
  return n;
}

/**
 * @brief Whether everything is either there or counted
 *
 * @param s simulation
 * @return true when nothing was lost or counted twice
 */
static bool counts_right(const sim_t *s) {
  const tally_t *t = &s->tally;
  return t->kills >= 0 && t->items >= 0 && t->score >= 0 && t->secrets >= 0 &&
         t->secrets <= t->secret_total &&
         t->kills + left(s, kind_is_enemy) == t->enemies &&
         t->items + left(s, kind_is_item) == t->item_total;
}

// Every rule. Numbers come first, because the others calculate with them.
static const rule_t RULES[] = {
    {"the player has what nobody can have", player_right},
    {"the player is dead", player_lives},
    {"the player falls or waits too long", player_calm},
    {"the player is in a wall", player_open},
    {"a thing cannot exist", things_right},
    {"an enemy is half dead or in a wall", enemies_right},
    {"a sector is not in its place", sectors_right},
    {"the player is squeezed", player_room},
    {"the counters do not add up", counts_right}};

const char *sane_level(const sim_t *s) {
  for (size_t i = 0; i < sizeof(RULES) / sizeof(RULES[0]); ++i)
    if (!RULES[i].holds(s))
      return RULES[i].text;
  return NULL;
}
