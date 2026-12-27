/**
 * @file player.h
 * @brief Header for player movement and health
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

#ifndef PLAYER_H
#define PLAYER_H

#include "sim.h"

// Walking speed in units per second.
#define PLAYER_SPEED 5.0f

/**
 * @brief Put a new player on the spawn point
 *
 * @param s simulation with a loaded level
 * @return none
 */
void player_spawn(sim_t *s);

/**
 * @brief Turn, walk, climb, fall and use what is in front
 *
 * @param s simulation
 * @param c intent
 * @return none
 */
void player_tick(sim_t *s, const cmd_t *c);

/**
 * @brief Hurt the player and end the level at zero health
 *
 * The difficulty scales the damage: half on easy, one and a half on hard.
 *
 * @param s simulation
 * @param damage damage before difficulty
 * @return none
 */
void player_hurt(sim_t *s, float damage);

#endif // PLAYER_H
