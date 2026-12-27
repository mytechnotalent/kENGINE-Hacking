/**
 * @file hud.h
 * @brief Header for the weapon view and the status bar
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

#ifndef HUD_H
#define HUD_H

#include "sim.h"

/**
 * @brief Load the weapon and item pictures
 *
 * @param none
 * @return true when every file was found
 */
bool hud_load(void);

/**
 * @brief Free the pictures
 *
 * @param none
 * @return none
 */
void hud_unload(void);

/**
 * @brief Weapon picture for the time since the last shot
 *
 * @param p player
 * @return frame 0 to 3
 */
int hud_frame(const player_t *p);

/**
 * @brief Draw the weapon, crosshair, status bar, keys and message
 *
 * @param s simulation
 * @return none
 */
void hud_draw(const sim_t *s);

#endif // HUD_H
