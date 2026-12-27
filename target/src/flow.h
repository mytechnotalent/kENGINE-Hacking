/**
 * @file flow.h
 * @brief Header for the way through the campaign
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

#ifndef FLOW_H
#define FLOW_H

#include "campaign.h"
#include "sim.h"

/**
 * @brief A run through the campaign
 */
typedef struct {
  int level;      // Current level, from 0, the count when finished.
  int skill;      // Difficulty.
  bool carrying;  // False before the first level is finished.
  player_t carry; // Player at the end of the last level.
  tally_t total;  // Counters of all finished levels.
  int ticks;      // Steps of all finished levels.
} flow_t;

/**
 * @brief Start a new run at the first level
 *
 * @param f run
 * @param skill 0 easy, 1 normal, 2 hard
 * @return none
 */
void flow_new(flow_t *f, int skill);

/**
 * @brief Map file of the current level, or the one a mod has for it
 *
 * @param f run
 * @return path, NULL when the run is over
 */
const char *flow_file(const flow_t *f);

/**
 * @brief Checksum of the map file of the current level
 *
 * @param f run
 * @return CRC-32 of all its bytes, 0 when there is none
 */
uint32_t flow_map_sum(const flow_t *f);

/**
 * @brief Load the current level and hand over the carried player
 *
 * Also used to try a level again: the player gets back what they had when
 * the level began.
 *
 * @param f run
 * @param s simulation to fill
 * @return false when the map cannot be loaded or the run is over
 */
bool flow_enter(const flow_t *f, sim_t *s);

/**
 * @brief Count a finished level and move to the next one
 *
 * @param f run
 * @param s simulation at the exit
 * @return true when there is another level
 */
bool flow_finish(flow_t *f, const sim_t *s);

#endif // FLOW_H
