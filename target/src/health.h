/**
 * @file health.h
 * @brief Header for health and armor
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

#ifndef HEALTH_H
#define HEALTH_H

#include <stdbool.h>

// Caps for health and armor.
#define HEALTH_MAX 100.0f
#define ARMOR_MAX 100.0f

/**
 * @brief Health and the armor that absorbs part of each hit
 */
typedef struct {
  float hp;     // Health left.
  float armor;  // Armor left.
  float absorb; // Fraction of damage armor takes, 0..1.
} health_t;

/**
 * @brief Start at the given values, clamped to the caps
 *
 * @param h health
 * @param hp health
 * @param armor armor
 * @param absorb fraction the armor takes
 * @return none
 */
void health_init(health_t *h, float hp, float armor, float absorb);

/**
 * @brief Apply a hit, armor first
 *
 * @param h health
 * @param amount damage
 * @return health actually lost
 */
float health_damage(health_t *h, float amount);

/**
 * @brief Restore health up to the cap
 *
 * @param h health
 * @param amount health gained
 * @return none
 */
void health_heal(health_t *h, float amount);

/**
 * @brief Pick up armor up to the cap
 *
 * @param h health
 * @param amount armor gained
 * @return none
 */
void health_add_armor(health_t *h, float amount);

/**
 * @brief Health as a fraction of its cap
 *
 * @param h health
 * @return 0..1
 */
float health_fraction(const health_t *h);

/**
 * @brief Whether health has run out
 *
 * @param h health
 * @return true at zero
 */
bool health_dead(const health_t *h);

#endif // HEALTH_H
