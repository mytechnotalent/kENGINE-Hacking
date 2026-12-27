/**
 * @file item.c
 * @brief Items on the floor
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

#include "item.h"
#include "raymath.h"

// Points for every item.
#define ITEM_SCORE 25

// Name shown when an item is taken, starting at K_MEDKIT.
static const char *const NAMES[] = {
    "Picked up a medkit",      "Picked up armor",
    "Picked up bullets",       "Picked up shells",
    "Picked up rockets",       "You got the shotgun!",
    "You got the chaingun!",   "You got the rocket launcher!",
    "Picked up the red key",   "Picked up the blue key",
    "Picked up the yellow key"};

/**
 * @brief Add ammunition up to the cap
 *
 * @param p player
 * @param a kind of ammunition
 * @param n rounds
 * @return false when the player is full
 */
static bool give_ammo(player_t *p, ammo_t a, int n) {
  if (p->ammo[a] >= AMMO_MAX[a])
    return false;
  p->ammo[a] = p->ammo[a] + n > AMMO_MAX[a] ? AMMO_MAX[a] : p->ammo[a] + n;
  return true;
}

/**
 * @brief Give a weapon with its ammunition
 *
 * A new weapon goes straight into the player's hands.
 *
 * @param p player
 * @param w weapon
 * @param n rounds
 * @return false when the player has it and is full
 */
static bool give_weapon(player_t *p, int w, int n) {
  bool fresh = !p->owned[w];
  p->owned[w] = true;
  if (fresh)
    p->weapon = w;
  return give_ammo(p, WEAPONS[w].ammo, n) || fresh;
}

/**
 * @brief Give health or armor
 *
 * @param h health
 * @param k K_MEDKIT or K_ARMOR
 * @return false when the player is full
 */
static bool give_body(health_t *h, kind_t k) {
  bool full = k == K_MEDKIT ? h->hp >= HEALTH_MAX : h->armor >= ARMOR_MAX;
  if (!full && k == K_MEDKIT)
    health_heal(h, (float)KINDS[k].amount);
  if (!full && k == K_ARMOR)
    health_add_armor(h, (float)KINDS[k].amount);
  return !full;
}

/**
 * @brief Give any item
 *
 * @param p player
 * @param k item kind
 * @return false when it would be wasted
 */
static bool give(player_t *p, kind_t k) {
  if (k >= K_KEY_RED)
    return p->keys[k - K_KEY_RED] = true;
  if (k >= K_SHOTGUN)
    return give_weapon(p, WEAPON_SHOTGUN + k - K_SHOTGUN, KINDS[k].amount);
  return k <= K_ARMOR ? give_body(&p->health, k)
                      : give_ammo(p, (ammo_t)(k - K_BULLETS), KINDS[k].amount);
}

/**
 * @brief Whether the player stands on an item, at about its height
 *
 * @param s simulation
 * @param e item
 * @return true on contact
 */
static bool touching(const sim_t *s, const ent_t *e) {
  float reach = PLAYER_RADIUS + KINDS[e->kind].radius;
  float dz = e->z - s->player.z;
  return Vector2Distance(e->pos, s->player.pos) <= reach && dz < 1.0f &&
         dz > -1.0f;
}

/**
 * @brief Take one item when the player touches it
 *
 * @param s simulation
 * @param e item
 * @return none
 */
static void take(sim_t *s, ent_t *e) {
  if (!touching(s, e) || !give(&s->player, e->kind))
    return;
  sim_say(s, NAMES[e->kind - K_MEDKIT]);
  e->kind = K_NONE, s->events |= EV_PICKUP;
  ++s->tally.items, s->tally.score += ITEM_SCORE;
}

void item_tick(sim_t *s) {
  for (int i = 0; i < ENT_MAX; ++i)
    if (kind_is_item(s->ents[i].kind))
      take(s, &s->ents[i]);
}
