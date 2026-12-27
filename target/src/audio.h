/**
 * @file audio.h
 * @brief Header for sounds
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

#ifndef AUDIO_H
#define AUDIO_H

#include <stdbool.h>

/**
 * @brief Open the sound device and load every sound
 *
 * @param none
 * @return true when every file was found
 */
bool audio_load(void);

/**
 * @brief Free the sounds and close the device
 *
 * @param none
 * @return none
 */
void audio_unload(void);

/**
 * @brief Set the volume of every sound
 *
 * @param volume 0 to 10
 * @return none
 */
void audio_volume(int volume);

/**
 * @brief Play a sound for every event of one step
 *
 * @param events event_t bits
 * @param weapon weapon in hand, chooses the sound of a shot
 * @return none
 */
void audio_events(unsigned events, int weapon);

/**
 * @brief Play the click of a menu
 *
 * @param none
 * @return none
 */
void audio_click(void);

#endif // AUDIO_H
