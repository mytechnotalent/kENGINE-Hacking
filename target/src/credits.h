/**
 * @file credits.h
 * @brief Header for the scrolling credits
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

#ifndef CREDITS_H
#define CREDITS_H

#include <stdbool.h>

/**
 * @brief Text that moves up the screen
 */
typedef struct {
  float scroll; // Way that the text has moved, in screen heights.
} credits_t;

/**
 * @brief Number of lines
 *
 * @param none
 * @return count
 */
int credits_count(void);

/**
 * @brief One line
 *
 * @param i line, 0 to credits_count() - 1
 * @return text, empty for a gap, headings begin with '*'
 */
const char *credits_line(int i);

/**
 * @brief Height of a line on the screen
 *
 * @param c credits
 * @param i line
 * @return 0 at the top, 1 at the bottom, outside of that not visible
 */
float credits_height(const credits_t *c, int i);

/**
 * @brief Move the text
 *
 * @param c credits, all zero at the start
 * @param fast true moves four times as fast
 * @param dt seconds since the last frame
 * @return true when the last line has left the screen
 */
bool credits_tick(credits_t *c, bool fast, float dt);

/**
 * @brief Draw the visible lines over a dark screen
 *
 * @param c credits
 * @return none
 */
void credits_draw(const credits_t *c);

#endif // CREDITS_H
