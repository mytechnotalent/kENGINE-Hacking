/**
 * @file enemy.h
 * @brief Header for enemies that see, chase and attack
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

#ifndef ENEMY_H
#define ENEMY_H

#include "sim.h"

/**
 * @brief Refresh the steps from every cell to the player
 *
 * @param s simulation
 * @return none
 */
void enemy_navigate(sim_t *s);

/**
 * @brief Walking steps from a point to the player
 *
 * @param s simulation
 * @param p point on the map
 * @return steps, -1 when there is no way
 */
int enemy_steps(const sim_t *s, Vector2 p);

/**
 * @brief Let every enemy think for one step
 *
 * @param s simulation
 * @return none
 */
void enemy_tick(sim_t *s);

#endif // ENEMY_H
