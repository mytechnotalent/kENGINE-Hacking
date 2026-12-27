/**
 * @file intro.h
 * @brief Header for the story before the first level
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

#ifndef INTRO_H
#define INTRO_H

#include <stdbool.h>

/**
 * @brief Text that appears letter by letter
 */
typedef struct {
  int page;   // Current page.
  float time; // Seconds on this page.
} intro_t;

/**
 * @brief Advance the text
 *
 * The first press shows the whole page, the second one turns it.
 *
 * @param t text state, all zero at the start
 * @param press true on the frame a key went down
 * @param dt seconds since the last frame
 * @return true after the last page
 */
bool intro_tick(intro_t *t, bool press, float dt);

/**
 * @brief Letters visible on the current page
 *
 * @param t text state
 * @return number of letters
 */
int intro_letters(const intro_t *t);

/**
 * @brief Draw the current page
 *
 * @param t text state
 * @return none
 */
void intro_draw(const intro_t *t);

#endif // INTRO_H
