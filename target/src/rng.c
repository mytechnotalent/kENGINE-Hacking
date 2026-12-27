/**
 * @file rng.c
 * @brief The pseudo-random generator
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

#include "rng.h"

// Multiplier and increment of the generator.
#define RNG_MUL 1664525u
#define RNG_INC 1013904223u

void rng_seed(rng_t *r, uint32_t seed) { r->state = seed; }

uint32_t rng_next(rng_t *r) {
  r->state = r->state * RNG_MUL + RNG_INC;
  return r->state;
}

int rng_range(rng_t *r, int min, int max) {
  if (max <= min)
    return min;
  uint64_t span = (uint64_t)((uint32_t)max - (uint32_t)min) + 1u;
  uint32_t pick = (uint32_t)((rng_next(r) * span) >> 32);
  return (int)((uint32_t)min + pick);
}

float rng_float(rng_t *r) {
  return (float)(rng_next(r) >> 8) * (1.0f / 16777216.0f);
}
