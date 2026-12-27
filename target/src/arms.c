/**
 * @file arms.c
 * @brief The weapon in hand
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

#include "arms.h"
#include "shot.h"
#include <math.h>

/**
 * @brief Take another weapon in hand
 *
 * @param p player
 * @param c intent
 * @return none
 */
static void switch_weapon(player_t *p, const cmd_t *c) {
  int w = c->weapon - 1;
  if (w >= 0 && w < WEAPON_COUNT && p->owned[w])
    p->weapon = w;
}

/**
 * @brief Fire one shot, or click when there is no ammunition
 *
 * @param s simulation
 * @param w weapon in hand
 * @return none
 */
static void fire(sim_t *s, const weapon_def_t *w) {
  int *rounds = &s->player.ammo[w->ammo];
  s->player.cooldown = w->cooldown;
  s->events |= *rounds > 0 ? EV_SHOT : EV_EMPTY;
  if (*rounds > 0)
    --*rounds, shot_player(s, w);
}

/**
 * @brief Fire when the trigger is held and the weapon is ready
 *
 * @param s simulation
 * @param c intent
 * @return none
 */
static void trigger(sim_t *s, const cmd_t *c) {
  player_t *p = &s->player;
  p->cooldown = fmaxf(0.0f, p->cooldown - SIM_DT);
  if (c->fire && p->cooldown <= 0.0f)
    fire(s, &WEAPONS[p->weapon]);
}

void arms_tick(sim_t *s, const cmd_t *c) {
  switch_weapon(&s->player, c);
  trigger(s, c);
}
