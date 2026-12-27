/**
 * @file sim.c
 * @brief The whole state of a level in play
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

#include "sim.h"
#include "arms.h"
#include "enemy.h"
#include "item.h"
#include "lines.h"
#include "mover.h"
#include "player.h"
#include "prof.h"
#include "shot.h"
#include "special.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

// Seconds a message stays on the HUD.
#define MESSAGE_TIME 3.0f
// Seed of every level, so that the same input gives the same game.
#define SEED 1993u
// Room above the head at which a rising lift turns round, in units. A lift
// rises 0.033 units per step.
#define HEAD_ROOM 0.05f

/**
 * @brief Count one placed thing in the totals
 *
 * @param s simulation
 * @param k kind
 * @return none
 */
static void count_thing(sim_t *s, kind_t k) {
  if (kind_is_enemy(k))
    ++s->tally.enemies;
  if (kind_is_item(k))
    ++s->tally.item_total;
}

/**
 * @brief Place one thing from the map
 *
 * @param s simulation
 * @param i thing index
 * @return none
 */
static void place(sim_t *s, int i) {
  const thing_t *t = &s->level.map.things[i];
  Vector2 pos = {(float)t->x + 0.5f, (float)t->y + 0.5f};
  kind_t k = kind_find(t->type);
  s->ents[i] = (ent_t){.kind = k, .pos = pos, .hp = KINDS[k].hp};
  s->ents[i].z = level_floor(&s->level, pos, 0.1f);
  count_thing(s, k);
}

/**
 * @brief Count the secret lines
 *
 * @param s simulation
 * @return none
 */
static void count_secrets(sim_t *s) {
  for (int i = 0; i < s->level.map.line_count; ++i)
    if (s->level.map.lines[i].special == SP_SECRET)
      ++s->tally.secret_total;
}

/**
 * @brief Place every thing and count the secrets
 *
 * @param s simulation
 * @return none
 */
static void populate(sim_t *s) {
  count_secrets(s);
  for (int i = 0; i < s->level.map.thing_count; ++i)
    place(s, i);
}

bool sim_load(sim_t *s, const char *path, int skill) {
  memset(s, 0, sizeof(*s));
  if (!level_load(&s->level, path))
    return false;
  s->skill = skill < 0 ? 0 : (skill > 2 ? 2 : skill);
  rng_seed(&s->rng, SEED), player_spawn(s), populate(s);
  return enemy_navigate(s), true;
}

void sim_carry(sim_t *s, const player_t *from) {
  s->player.health = from->health;
  s->player.weapon = from->weapon;
  memcpy(s->player.ammo, from->ammo, sizeof(from->ammo));
  memcpy(s->player.owned, from->owned, sizeof(from->owned));
}

/**
 * @brief Mark the sectors touched by the player or a living enemy
 *
 * @param s simulation
 * @param busy flags per sector id
 * @return none
 */
static void mark_bodies(const sim_t *s, bool busy[DEF_MAX]) {
  level_mark(&s->level, s->player.pos, PLAYER_RADIUS, busy);
  for (int i = 0; i < ENT_MAX; ++i)
    if (kind_is_enemy(s->ents[i].kind) && !s->ents[i].dead)
      level_mark(&s->level, s->ents[i].pos, PLAYER_RADIUS, busy);
}

/**
 * @brief Send every returning lift under the player down again
 *
 * @param s simulation
 * @return none
 */
static void turn_lifts(sim_t *s) {
  bool under[DEF_MAX] = {false};
  level_mark(&s->level, s->player.pos, PLAYER_RADIUS, under);
  for (int i = 1; i < DEF_MAX; ++i)
    if (under[i] && s->level.movers[i].lift &&
        s->level.movers[i].state == MOVE_BACK)
      s->level.movers[i].state = MOVE_AWAY;
}

/**
 * @brief Whether a rising lift is about to press the player against a ceiling
 *
 * A player who stands half on a lift keeps the ceiling next to it above one
 * shoulder.
 *
 * @param s simulation
 * @return true when less than HEAD_ROOM is left
 */
static bool pinched(const sim_t *s) {
  const player_t *p = &s->player;
  return !level_fits(&s->level, p->pos, p->z, PLAYER_RADIUS,
                     PLAYER_HEIGHT + HEAD_ROOM);
}

/**
 * @brief Move the doors, lifts and the message clock
 *
 * @param s simulation
 * @return none
 */
static void tick_world(sim_t *s) {
  bool busy[DEF_MAX] = {false};
  mark_bodies(s, busy);
  pinched(s) ? turn_lifts(s) : (void)0;
  mover_tick(&s->level, busy, SIM_DT);
  s->message_time = fmaxf(0.0f, s->message_time - SIM_DT);
  ++s->tick;
}

/**
 * @brief Let everything act once, one zone of the profiler after the other
 *
 * @param s simulation
 * @param c player intent
 * @return none
 */
static void act(sim_t *s, const cmd_t *c) {
  Vector2 before = s->player.pos;
  prof_begin("doors"), tick_world(s);
  prof_next("player"), player_tick(s, c), lines_walk(s, before);
  prof_next("items"), item_tick(s), prof_next("weapons"), arms_tick(s, c);
  prof_next("enemies"), enemy_tick(s), prof_next("shots"), shot_tick(s);
  prof_end();
}

void sim_tick(sim_t *s, const cmd_t *c) {
  s->events = 0;
  if (s->status == SIM_PLAYING)
    prof_begin("step"), act(s, c), prof_end();
}

void sim_say(sim_t *s, const char *text) {
  snprintf(s->message, sizeof(s->message), "%s", text);
  s->message_time = MESSAGE_TIME;
}

Vector3 sim_eye(const sim_t *s) {
  return (Vector3){s->player.pos.x, s->player.z + PLAYER_EYE, s->player.pos.y};
}

Vector3 sim_look(const sim_t *s) {
  float c = cosf(s->player.pitch);
  return (Vector3){sinf(s->player.yaw) * c, sinf(s->player.pitch),
                   -cosf(s->player.yaw) * c};
}
