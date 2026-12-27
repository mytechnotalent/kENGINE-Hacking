/**
 * @file ticker.c
 * @brief The fixed-step accumulator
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

#include "ticker.h"

void ticker_init(ticker_t *t, float dt) {
  t->dt = dt > 0.0f ? dt : 1.0f / 60.0f;
  t->accumulator = 0.0f;
  t->ticks = 0;
}

/**
 * @brief Take up to max_ticks steps out of the accumulator
 *
 * @param t ticker
 * @param max_ticks safety limit
 * @return steps taken
 */
static int run_steps(ticker_t *t, int max_ticks) {
  int steps = 0;
  while (steps < max_ticks && t->accumulator >= t->dt) {
    t->accumulator -= t->dt;
    ++steps;
  }
  return steps;
}

int ticker_update(ticker_t *t, float frame_dt, int max_ticks) {
  t->accumulator += frame_dt;
  int steps = run_steps(t, max_ticks);
  if (max_ticks > 0 && t->accumulator >= t->dt)
    t->accumulator = 0.0f;
  t->ticks += steps;
  return steps;
}

float ticker_alpha(const ticker_t *t) { return t->accumulator / t->dt; }
