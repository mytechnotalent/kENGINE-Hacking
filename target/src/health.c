/**
 * @file health.c
 * @brief Health and armor
 * @author Kevin Thomas
 * @date 2026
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
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
 * DEALINGS IN THE SOFTWARE.
 */

#include "health.h"
#include <math.h>

/**
 * @brief Clamp a value between two limits
 *
 * @param v value
 * @param lo lowest
 * @param hi highest
 * @return clamped value
 */
static float clampf(float v, float lo, float hi) {
  return v < lo ? lo : (v > hi ? hi : v);
}

void health_init(health_t *h, float hp, float armor, float absorb) {
  h->hp = clampf(hp, 0.0f, HEALTH_MAX);
  h->armor = clampf(armor, 0.0f, ARMOR_MAX);
  h->absorb = clampf(absorb, 0.0f, 1.0f);
}

/**
 * @brief Armor share of a hit, limited by armor left
 *
 * @param h health
 * @param amount damage
 * @return absorbed damage
 */
static float absorb_hit(health_t *h, float amount) {
  float absorbed = fminf(h->armor, amount * h->absorb);
  h->armor -= absorbed;
  return absorbed;
}

float health_damage(health_t *h, float amount) {
  if (amount <= 0.0f)
    return 0.0f;
  float absorbed = absorb_hit(h, amount);
  float lost = fminf(h->hp, amount - absorbed);
  h->hp -= lost;
  return lost;
}

void health_heal(health_t *h, float amount) {
  if (amount <= 0.0f)
    return;
  h->hp = fminf(HEALTH_MAX, h->hp + amount);
}

void health_add_armor(health_t *h, float amount) {
  if (amount <= 0.0f)
    return;
  h->armor = fminf(ARMOR_MAX, h->armor + amount);
}

float health_fraction(const health_t *h) { return h->hp / HEALTH_MAX; }

bool health_dead(const health_t *h) { return h->hp <= 0.0f; }
