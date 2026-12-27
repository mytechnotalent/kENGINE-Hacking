/**
 * @file goals.c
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

#include "goals.h"

const goal_t GOALS[GOAL_COUNT] = {
    [GOAL_WORK] = {"slow frame", 4.0f, "ms"},
    [GOAL_JERK] = {"worst frame", 16.7f, "ms"},
    [GOAL_LEVEL] = {"load a level", 100.0f, "ms"},
    [GOAL_START] = {"pictures and sounds", 1000.0f, "ms"},
    [GOAL_MEMORY] = {"most memory", 128.0f, "MB"},
};

bool goal_met(goal_id_t id, float value) { return value <= GOALS[id].limit; }

float goal_used(goal_id_t id, float value) {
  return 100.0f * value / GOALS[id].limit;
}
