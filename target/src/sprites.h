/**
 * @file sprites.h
 * @brief Header for drawing enemies and items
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

#ifndef SPRITES_H
#define SPRITES_H

#include "sim.h"

/**
 * @brief Load the pictures of all enemies and items
 *
 * @param none
 * @return true when every file was found
 */
bool sprites_load(void);

/**
 * @brief Free the pictures
 *
 * @param none
 * @return none
 */
void sprites_unload(void);

/**
 * @brief Picture number of an enemy, 0 to 7
 *
 * @param e enemy
 * @param tick steps played, moves the legs
 * @return frame: 0-3 walk, 4 warning, 5 attack, 6 hurt, 7 dead
 */
int sprites_frame(const ent_t *e, int tick);

/**
 * @brief Draw everything that stands, lies or flies, far things first
 *
 * Call it between BeginMode3D and EndMode3D, after the level.
 *
 * @param s simulation
 * @param eye viewer
 * @return none
 */
void sprites_draw(const sim_t *s, Vector3 eye);

#endif // SPRITES_H
