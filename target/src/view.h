/**
 * @file view.h
 * @brief Header for the picture of the running game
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

#ifndef VIEW_H
#define VIEW_H

#include "sim.h"

/**
 * @brief Camera at the player's eyes
 *
 * @param s simulation
 * @param from eyes one step earlier
 * @param alpha part of the next step that has passed, 0 to 1
 * @param angle vertical view angle in degrees
 * @return camera between the last two steps
 */
Camera3D view_camera(const sim_t *s, Vector3 from, float alpha, float angle);

/**
 * @brief Draw the level, its things and the HUD
 *
 * @param s simulation
 * @param c camera
 * @return none
 */
void view_draw(const sim_t *s, Camera3D c);

#endif // VIEW_H
