/**
 * @file goals.h
 * @brief The limits the game promises to keep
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

#ifndef GOALS_H
#define GOALS_H

#include <stdbool.h>

/**
 * @brief What is measured
 */
typedef enum {
  GOAL_WORK,   // Work of a slow frame.
  GOAL_JERK,   // Work of the worst frame.
  GOAL_LEVEL,  // Loading one level.
  GOAL_START,  // Loading pictures and sounds at the start.
  GOAL_MEMORY, // Most memory in use.
  GOAL_COUNT,  // Number of goals.
} goal_id_t;

/**
 * @brief One limit
 */
typedef struct {
  const char *name; // What is measured.
  float limit;      // Largest value that is still good.
  const char *unit; // Unit of the limit.
} goal_t;

/**
 * @brief Table of limits, indexed by goal_id_t
 */
extern const goal_t GOALS[GOAL_COUNT];

/**
 * @brief Whether a value keeps its limit
 *
 * @param id goal
 * @param value measured value
 * @return true up to the limit, false above it and for a value that is no
 * number
 */
bool goal_met(goal_id_t id, float value);

/**
 * @brief How much of the limit is used
 *
 * @param id goal
 * @param value measured value
 * @return percent, 100 at the limit
 */
float goal_used(goal_id_t id, float value);

#endif // GOALS_H
