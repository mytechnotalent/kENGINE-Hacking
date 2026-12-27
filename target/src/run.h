/**
 * @file run.h
 * @brief Header for a run through many caves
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

#ifndef RUN_H
#define RUN_H

#include "cave.h"

// Points for every lamp that is lit. Oil that is left counts one point each.
#define RUN_LAMP 10

/**
 * @brief One run, from the first cave until the player is lost
 */
typedef struct {
  cave_t cave;   // The current cave.
  unsigned seed; // Number that decides every cave of the run.
  int depth;     // Level, from 1.
  int score;     // Points of this run.
  int best;      // Most points of all runs.
} run_t;

/**
 * @brief Begin a run; the best score is kept
 *
 * @param r run
 * @param seed number that decides every cave
 * @return none
 */
void run_start(run_t *r, unsigned seed);

/**
 * @brief Play one turn and count the points
 *
 * @param r run
 * @param dx step to the right, -1 to 1
 * @param dy step down, -1 to 1
 * @return true when a turn was played
 */
bool run_turn(run_t *r, int dx, int dy);

/**
 * @brief Go on after the end of a cave
 *
 * After a win the next cave is one level deeper. After a loss a new run
 * begins. Nothing happens while the cave goes on.
 *
 * @param r run
 * @param seed number for a new run
 * @return none
 */
void run_next(run_t *r, unsigned seed);

/**
 * @brief Keep the best score in a file
 *
 * @param r run
 * @param path file, "" when there is none
 * @return true on success
 */
bool run_save(const run_t *r, const char *path);

/**
 * @brief Read the best score, 0 when the file is missing or damaged
 *
 * @param r run
 * @param path file
 * @return true when the file was good
 */
bool run_load(run_t *r, const char *path);

#endif // RUN_H
