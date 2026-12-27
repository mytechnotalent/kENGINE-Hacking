/**
 * @file polish_draw.h
 * @brief Header for drawing and hearing the effects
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

#ifndef POLISH_DRAW_H
#define POLISH_DRAW_H

#include "polish.h"

/**
 * @brief Load the footstep, after audio_load has opened the sound device
 *
 * @param none
 * @return true when the file was found
 */
bool polish_load(void);

/**
 * @brief Free the footstep, before audio_unload closes the sound device
 *
 * @param none
 * @return none
 */
void polish_unload(void);

/**
 * @brief Set the volume of the footstep
 *
 * @param volume 0 to 10
 * @return none
 */
void polish_volume(int volume);

/**
 * @brief Play a footstep when one is due
 *
 * @param p effects
 * @return none
 */
void polish_sound(const polish_t *p);

/**
 * @brief Draw the sparks, between BeginMode3D and EndMode3D
 *
 * @param p effects
 * @return none
 */
void polish_sparks(const polish_t *p);

/**
 * @brief Draw the red and the white flash over the whole window
 *
 * @param p effects
 * @return none
 */
void polish_flash(const polish_t *p);

#endif // POLISH_DRAW_H
