/**
 * @file lines.c
 * @brief Lines that do something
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

#include "lines.h"
#include "mover.h"
#include "raymath.h"
#include "special.h"
#include <math.h>

// How far the player can reach, in units.
#define REACH 1.4f

// Messages for the red, blue and yellow door.
static const char *const KEY_TEXT[3] = {
    "You need the red key", "You need the blue key", "You need the yellow key"};

/**
 * @brief Refuse an action with a message
 *
 * @param s simulation
 * @param text message
 * @return none
 */
static void deny(sim_t *s, const char *text) {
  s->events |= EV_DENIED;
  sim_say(s, text);
}

/**
 * @brief Open a door, asking for its key first
 *
 * @param s simulation
 * @param line line used
 * @return none
 */
static void open_door(sim_t *s, const linedef_t *line) {
  int key = line->special == SP_DOOR ? -1 : line->special - SP_DOOR_RED;
  if (key >= 0 && !s->player.keys[key])
    deny(s, KEY_TEXT[key]);
  else if (mover_start(&s->level, line->tag, false))
    s->events |= EV_DOOR;
}

/**
 * @brief Whether a boss still guards the exit
 *
 * @param s simulation
 * @return true while one lives
 */
static bool boss_alive(const sim_t *s) {
  for (int i = 0; i < ENT_MAX; ++i)
    if (s->ents[i].kind == K_BOSS && !s->ents[i].dead)
      return true;
  return false;
}

/**
 * @brief Finish the level unless a boss lives
 *
 * @param s simulation
 * @return none
 */
static void leave(sim_t *s) {
  if (boss_alive(s))
    deny(s, "The Warden still stands");
  else
    s->status = SIM_DONE;
}

/**
 * @brief Do what a lift or exit line does, by use or by walking
 *
 * @param s simulation
 * @param line line
 * @return none
 */
static void act_both(sim_t *s, const linedef_t *line) {
  if (line->special == SP_EXIT)
    leave(s);
  if (line->special == SP_LIFT && mover_start(&s->level, line->tag, true))
    s->events |= EV_DOOR;
}

/**
 * @brief Whether a line opens a door
 *
 * @param line line
 * @return true for every kind of door
 */
static bool is_door(const linedef_t *line) {
  return line->special == SP_DOOR ||
         (line->special >= SP_DOOR_RED && line->special <= SP_DOOR_YELLOW);
}

/**
 * @brief Point the player can just touch
 *
 * @param p player
 * @return point REACH units ahead
 */
static Vector2 hand(const player_t *p) {
  Vector2 dir = {sinf(p->yaw), -cosf(p->yaw)};
  return Vector2Add(p->pos, Vector2Scale(dir, REACH));
}

void lines_use(sim_t *s) {
  int i = level_crossed(&s->level, s->player.pos, hand(&s->player), 0);
  if (i >= 0 && is_door(&s->level.map.lines[i]))
    open_door(s, &s->level.map.lines[i]);
  else if (i >= 0)
    act_both(s, &s->level.map.lines[i]);
}

/**
 * @brief Count a secret the first time
 *
 * @param s simulation
 * @param i line index
 * @return none
 */
static void secret(sim_t *s, int i) {
  if (s->found[i])
    return;
  s->found[i] = true, ++s->tally.secrets;
  s->events |= EV_SECRET;
  sim_say(s, "A secret is revealed!");
}

/**
 * @brief Move the player to the sector with a tag
 *
 * @param s simulation
 * @param tag sector tag
 * @return none
 */
static void teleport(sim_t *s, int tag) {
  Vector2 to;
  if (!level_tag_center(&s->level, tag, &to))
    return;
  s->player.pos = to, s->player.vz = 0.0f;
  s->player.z = level_floor(&s->level, to, PLAYER_RADIUS);
  s->events |= EV_TELEPORT;
}

/**
 * @brief Trigger one crossed line
 *
 * @param s simulation
 * @param i line index
 * @return none
 */
static void walk_line(sim_t *s, int i) {
  const linedef_t *line = &s->level.map.lines[i];
  if (line->special == SP_SECRET)
    secret(s, i);
  if (line->special == SP_TELEPORT)
    teleport(s, line->tag);
  act_both(s, line);
}

void lines_walk(sim_t *s, Vector2 before) {
  Vector2 now = s->player.pos;
  if (before.x == now.x && before.y == now.y)
    return;
  int i = level_crossed(&s->level, before, now, 0);
  for (; i >= 0; i = level_crossed(&s->level, before, now, i + 1))
    walk_line(s, i);
}
