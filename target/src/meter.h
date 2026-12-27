/**
 * @file meter.h
 * @brief Measures the running game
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

#ifndef METER_H
#define METER_H

#include "budget.h"

/**
 * @brief Remember the length of the last frame and begin a new one
 *
 * @param ms milliseconds
 * @return none
 */
void meter_frame(float ms);

/**
 * @brief End one part of the frame
 *
 * @param p part
 * @return none
 */
void meter_part(part_t p);

/**
 * @brief Start to measure a loading
 *
 * @param none
 * @return none
 */
void meter_load(void);

/**
 * @brief End one part of the loading and tell the terminal how long it took
 *
 * @param name what was loaded, must stay valid
 * @return none
 */
void meter_loaded(const char *name);

/**
 * @brief Show the panel, or hide it again
 *
 * @param none
 * @return none
 */
void meter_toggle(void);

/**
 * @brief Draw the panel when it is shown
 *
 * @param none
 * @return none
 */
void meter_draw(void);

#endif // METER_H
