/**
 * @file budget.h
 * @brief Where the time of one frame goes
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

#ifndef BUDGET_H
#define BUDGET_H

/**
 * @brief Parts of a frame
 */
typedef enum {
  PART_UPDATE, // Keys and simulation steps.
  PART_DRAW,   // Describing the picture for the graphics card.
  PART_WAIT,   // Handing it over and waiting for the screen.
  PART_COUNT,  // Number of parts.
} part_t;

/**
 * @brief Time spent in one frame
 */
typedef struct {
  float ms[PART_COUNT]; // Milliseconds per part.
  double last;          // Clock at the end of the last part.
} budget_t;

/**
 * @brief Begin a frame
 *
 * @param b budget
 * @param now clock in milliseconds
 * @return none
 */
void budget_start(budget_t *b, double now);

/**
 * @brief Give the time since the last call to a part
 *
 * @param b budget
 * @param p part that has ended
 * @param now clock in milliseconds
 * @return none
 */
void budget_end(budget_t *b, part_t p, double now);

/**
 * @brief Time of the frame without the waiting
 *
 * @param b budget
 * @return milliseconds
 */
float budget_work(const budget_t *b);

/**
 * @brief Time one frame may take
 *
 * @param rate frames per second, above 0
 * @return milliseconds
 */
float budget_limit(int rate);

/**
 * @brief Part of the budget that some work needs
 *
 * @param ms milliseconds of work
 * @param rate frames per second, above 0
 * @return percent, more than 100 when the work does not fit
 */
float budget_share(float ms, int rate);

#endif // BUDGET_H
