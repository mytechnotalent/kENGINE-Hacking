/**
 * @file frametime.c
 * @brief The last frame times and what they say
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

#include "frametime.h"
#include <stdlib.h>
#include <string.h>

void frametime_add(frametime_t *f, float ms) {
  f->ms[f->next] = ms;
  f->next = (f->next + 1) % FRAMES_KEPT;
  f->count += f->count < FRAMES_KEPT;
}

/**
 * @brief Order for qsort: short times first
 *
 * @param a first time
 * @param b second time
 * @return negative when a is shorter
 */
static int shorter(const void *a, const void *b) {
  float x = *(const float *)a, y = *(const float *)b;
  return (x > y) - (x < y);
}

/**
 * @brief Add up a list
 *
 * @param ms times
 * @param n number of times
 * @return sum
 */
static double sum(const float *ms, int n) {
  double total = 0.0;
  for (int i = 0; i < n; ++i)
    total += ms[i];
  return total;
}

pace_t pace_of(float *ms, int n) {
  if (n <= 0)
    return (pace_t){0};
  qsort(ms, (size_t)n, sizeof(ms[0]), shorter);
  int rank = (n * 99 + 99) / 100;
  return (pace_t){(float)(sum(ms, n) / n), ms[rank - 1], ms[n - 1]};
}

pace_t frametime_pace(const frametime_t *f) {
  float copy[FRAMES_KEPT];
  memcpy(copy, f->ms, sizeof(copy));
  return pace_of(copy, f->count);
}

float pace_rate(float ms) { return ms > 0.0f ? 1000.0f / ms : 0.0f; }
