/**
 * @file replay.h
 * @brief The bot plays the campaign for a measurement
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

#ifndef REPLAY_H
#define REPLAY_H

#include "sim.h"

// Most frames of one level: ten minutes.
#define REPLAY_MAX 36000

/**
 * @brief Load a level for the bot on normal difficulty
 *
 * @param level number in the campaign, from 0
 * @return true on success
 */
bool replay_load(int level);

/**
 * @brief Ask the bot what to do next
 *
 * @param c receives the command
 * @return false when the level is over
 */
bool replay_think(cmd_t *c);

/**
 * @brief The level in play
 *
 * @param none
 * @return simulation, one step further after every sim_tick
 */
sim_t *replay_sim(void);

/**
 * @brief Draw the level from the eyes of the player on the canvas
 *
 * The graphics card may still be working when this returns.
 *
 * @param none
 * @return none
 */
void replay_draw(void);

/**
 * @brief Choose who draws the walls from now on
 *
 * @param draw function with the parameters of world_draw
 * @return none
 */
void replay_walls(void (*draw)(const level_t *, Vector3));

#endif // REPLAY_H
