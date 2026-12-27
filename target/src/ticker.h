/**
 * @file ticker.h
 * @brief Header for the fixed-step accumulator
 * @author Kevin Thomas
 * @date 2026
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

#ifndef TICKER_H
#define TICKER_H

/**
 * @brief Fixed-step accumulator
 */
typedef struct {
  float dt;          // Fixed step in seconds.
  float accumulator; // Time not yet simulated.
  int ticks;         // Steps run since init.
} ticker_t;

/**
 * @brief Set the fixed step and clear the state
 *
 * @param t ticker
 * @param dt step in seconds, clamped above zero
 * @return none
 */
void ticker_init(ticker_t *t, float dt);

/**
 * @brief Add a frame's time and take as many fixed steps as fit
 *
 * @param t ticker
 * @param frame_dt seconds since the last frame
 * @param max_ticks safety limit per frame
 * @return steps to simulate now
 */
int ticker_update(ticker_t *t, float frame_dt, int max_ticks);

/**
 * @brief Fraction of a step left over, for render interpolation
 *
 * @param t ticker
 * @return value in [0, 1)
 */
float ticker_alpha(const ticker_t *t);

#endif // TICKER_H
