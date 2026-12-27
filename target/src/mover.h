/**
 * @file mover.h
 * @brief Header for doors and lifts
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

#ifndef MOVER_H
#define MOVER_H

#include "level.h"

// Speeds in units per second.
#define DOOR_SPEED 3.0f
#define LIFT_SPEED 2.0f
// Seconds a door stays open and a lift stays down.
#define MOVER_WAIT 3.0f

/**
 * @brief Start every resting sector with a tag
 *
 * A door raises its ceiling to the ceiling next to it. A lift lowers its
 * floor to the lowest floor next to it. Both come back after a pause.
 *
 * @param l level
 * @param tag sector tag, 0 does nothing
 * @param lift true for lifts, false for doors
 * @return true when something started to move
 */
bool mover_start(level_t *l, int tag, bool lift);

/**
 * @brief Advance every moving sector
 *
 * @param l level
 * @param busy sectors with a body in them, whose doors must not close
 * @param dt seconds
 * @return none
 */
void mover_tick(level_t *l, const bool busy[DEF_MAX], float dt);

#endif // MOVER_H
