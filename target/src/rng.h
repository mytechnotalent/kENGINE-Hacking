/**
 * @file rng.h
 * @brief Header for the pseudo-random generator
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

#ifndef RNG_H
#define RNG_H

#include <stdint.h>

/**
 * @brief A linear congruential generator
 */
typedef struct {
  uint32_t state; // Current value in the sequence.
} rng_t;

/**
 * @brief Set the starting state
 *
 * @param r random generator
 * @param seed starting value
 * @return none
 */
void rng_seed(rng_t *r, uint32_t seed);

/**
 * @brief Next 32-bit value
 *
 * @param r random generator
 * @return next value
 */
uint32_t rng_next(rng_t *r);

/**
 * @brief Next value in an inclusive integer range
 *
 * @param r random generator
 * @param min lowest value
 * @param max highest value
 * @return value in [min, max], min when the range is empty
 */
int rng_range(rng_t *r, int min, int max);

/**
 * @brief Next value in [0, 1)
 *
 * @param r random generator
 * @return float below 1
 */
float rng_float(rng_t *r);

#endif // RNG_H
