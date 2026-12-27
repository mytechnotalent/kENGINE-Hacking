/**
 * @file prof.h
 * @brief Named zones that measure where the time goes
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

#ifndef PROF_H
#define PROF_H

#include <stdbool.h>

// Most zones with different names.
#define ZONE_MAX 32

/**
 * @brief Times of one zone
 */
typedef struct {
  const char *name; // Name.
  int calls;        // How often the zone was entered.
  double total;     // Milliseconds between begin and end.
  double inner;     // The part of total spent in zones inside this one.
} zone_t;

/**
 * @brief Switch the measuring on or off, and forget all zones
 *
 * While it is off, the other functions return at once.
 *
 * @param on true to measure
 * @return none
 */
void prof_enable(bool on);

/**
 * @brief Use another clock, so that a test can say what time it is
 *
 * @param clock function that returns milliseconds, NULL for the real clock
 * @return none
 */
void prof_clock(double (*clock)(void));

/**
 * @brief Enter a zone, inside the zone that is open now
 *
 * @param name name, must stay valid
 * @return none
 */
void prof_begin(const char *name);

/**
 * @brief Leave the zone that was entered last
 *
 * @param none
 * @return none
 */
void prof_end(void);

/**
 * @brief Leave a zone and enter the next one
 *
 * @param name name of the next zone
 * @return none
 */
void prof_next(const char *name);

/**
 * @brief Number of zones
 *
 * @param none
 * @return count
 */
int prof_count(void);

/**
 * @brief One zone, in the order of the first visit
 *
 * @param i number from 0 to prof_count() - 1
 * @return copy of the zone
 */
zone_t prof_zone(int i);

/**
 * @brief Time spent in a zone itself, not in the zones inside it
 *
 * @param z zone
 * @return milliseconds
 */
double prof_own(const zone_t *z);

#endif // PROF_H
