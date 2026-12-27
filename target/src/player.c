/**
 * @file player.c
 * @brief Player movement and health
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

#include "player.h"
#include "lines.h"
#include "raymath.h"
#include <math.h>

// Downward acceleration in units per second squared.
#define GRAVITY 20.0f
// Largest pitch in radians.
#define PITCH_MAX 1.2f
// Speed of climbing a step, so stairs feel smooth.
#define CLIMB_SPEED 6.0f
// Bullets at the start of a new game.
#define START_BULLETS 50

// Damage factor for easy, normal and hard.
static const float SKILL_DAMAGE[3] = {0.5f, 1.0f, 1.5f};

void player_spawn(sim_t *s) {
  player_t *p = &s->player;
  p->pos = Vector2AddValue(s->level.map.spawn, 0.5f);
  p->z = level_floor(&s->level, p->pos, PLAYER_RADIUS);
  p->yaw = level_start_yaw(&s->level), p->owned[WEAPON_PISTOL] = true;
  p->ammo[AMMO_BULLETS] = START_BULLETS;
  health_init(&p->health, HEALTH_MAX, 0.0f, 0.5f);
}

/**
 * @brief Turn the player
 *
 * @param p player
 * @param c intent
 * @return none
 */
static void look(player_t *p, const cmd_t *c) {
  p->yaw = fmodf(p->yaw + c->turn, 2.0f * PI);
  p->pitch = Clamp(p->pitch + c->tilt, -PITCH_MAX, PITCH_MAX);
}

/**
 * @brief Walk along the view direction
 *
 * Walking diagonally is not faster: the input is shortened to length one.
 *
 * @param s simulation
 * @param c intent
 * @return none
 */
static void walk(sim_t *s, const cmd_t *c) {
  player_t *p = &s->player;
  Vector2 in = {c->strafe, -c->forward};
  in = Vector2Rotate(Vector2ClampValue(in, 0.0f, 1.0f), p->yaw);
  Vector2 move = Vector2Scale(in, PLAYER_SPEED * SIM_DT);
  p->pos =
      level_slide(&s->level, p->pos, move, p->z, PLAYER_RADIUS, PLAYER_HEIGHT);
}

/**
 * @brief Climb up to the floor or fall down to it
 *
 * @param s simulation
 * @return none
 */
static void settle(sim_t *s) {
  player_t *p = &s->player;
  float floor = level_floor(&s->level, p->pos, PLAYER_RADIUS);
  p->vz = p->z > floor ? p->vz - GRAVITY * SIM_DT : 0.0f;
  p->z = p->z > floor ? fmaxf(floor, p->z + p->vz * SIM_DT)
                      : fminf(floor, p->z + CLIMB_SPEED * SIM_DT);
}

void player_tick(sim_t *s, const cmd_t *c) {
  look(&s->player, c), walk(s, c), settle(s);
  if (c->use)
    lines_use(s);
}

void player_hurt(sim_t *s, float damage) {
  health_damage(&s->player.health, damage * SKILL_DAMAGE[s->skill]);
  s->events |= EV_HURT;
  if (health_dead(&s->player.health))
    s->status = SIM_DEAD;
}
