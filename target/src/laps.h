/**
 * @file laps.h
 * @brief Times of one piece of work after the other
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

#ifndef LAPS_H
#define LAPS_H

// Most laps of one measurement.
#define LAP_MAX 8

/**
 * @brief A row of laps
 */
typedef struct {
  const char *name[LAP_MAX]; // What was done.
  float ms[LAP_MAX];         // How long it took in milliseconds.
  int count;                 // Laps stored.
  double last;               // Clock at the end of the last lap.
} laps_t;

/**
 * @brief Forget all laps and start the clock
 *
 * @param l laps
 * @param now clock in milliseconds
 * @return none
 */
void laps_start(laps_t *l, double now);

/**
 * @brief End a lap, the next one begins at the same moment
 *
 * When all places are taken, the time is added to the last lap.
 *
 * @param l laps
 * @param name what was done, must stay valid
 * @param now clock in milliseconds
 * @return length of the lap in milliseconds
 */
float laps_mark(laps_t *l, const char *name, double now);

/**
 * @brief Sum of all laps
 *
 * @param l laps
 * @return milliseconds
 */
float laps_total(const laps_t *l);

#endif // LAPS_H
