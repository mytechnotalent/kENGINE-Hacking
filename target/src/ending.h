/**
 * @file ending.h
 * @brief Header for the results of a level and of the whole run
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

#ifndef ENDING_H
#define ENDING_H

#include "sim.h"

/**
 * @brief Part of a total in percent
 *
 * @param part counted
 * @param all total
 * @return 0 to 100, 100 when there was nothing to count
 */
int ending_percent(int part, int all);

/**
 * @brief Time as minutes and seconds
 *
 * @param ticks simulation steps
 * @return text such as "2:05", valid for a few calls
 */
const char *ending_time(int ticks);

/**
 * @brief Rank for a whole run
 *
 * @param t totals
 * @return "Keeper", "Hunter" or "Survivor"
 */
const char *ending_rank(const tally_t *t);

/**
 * @brief Draw counters with a title
 *
 * @param title text above
 * @param t counters
 * @param ticks simulation steps
 * @return none
 */
void ending_draw(const char *title, const tally_t *t, int ticks);

#endif // ENDING_H
