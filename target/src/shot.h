/**
 * @file shot.h
 * @brief Header for shots, projectiles and explosions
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

#ifndef SHOT_H
#define SHOT_H

#include "sim.h"

/**
 * @brief Fire one shot of a weapon from the player's eyes
 *
 * @param s simulation
 * @param w weapon
 * @return none
 */
void shot_player(sim_t *s, const weapon_def_t *w);

/**
 * @brief Launch a projectile
 *
 * @param s simulation
 * @param kind K_FIREBALL or K_ROCKET
 * @param from start, y is height
 * @param vel velocity in units per second
 * @param damage damage on a direct hit
 * @return none
 */
void shot_launch(sim_t *s, kind_t kind, Vector3 from, Vector3 vel,
                 float damage);

/**
 * @brief Move every projectile and resolve its hits
 *
 * @param s simulation
 * @return none
 */
void shot_tick(sim_t *s);

/**
 * @brief Hurt one enemy, wake it, and lay it down at zero health
 *
 * @param s simulation
 * @param i entity index
 * @param damage damage
 * @return none
 */
void shot_hurt(sim_t *s, int i, float damage);

#endif // SHOT_H
