/**
 * @file review.c
 * @brief Compares a measurement with an earlier one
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

#include "review.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

// Room for one line of the file.
#define LINE 80

bool results_add(results_t *r, const char *name, float value) {
  if (r->count == RESULT_MAX)
    return false;
  result_t *to = &r->list[r->count++];
  to->value = value;
  return snprintf(to->name, sizeof(to->name), "%s", name) >= 0;
}

const result_t *results_find(const results_t *r, const char *name) {
  for (int i = 0; i < r->count; ++i)
    if (strcmp(r->list[i].name, name) == 0)
      return &r->list[i];
  return NULL;
}

bool results_save(const results_t *r, const char *path) {
  FILE *f = fopen(path, "w");
  bool ok = f != NULL;
  for (int i = 0; ok && i < r->count; ++i)
    ok = fprintf(f, "%.5f %s\n", r->list[i].value, r->list[i].name) > 0;
  return f != NULL && fclose(f) == 0 && ok;
}

/**
 * @brief Read one line
 *
 * @param r results
 * @param line text such as "0.21000 The Archive"
 * @return false when the number or the name is missing, or no place is left
 */
static bool read_line(results_t *r, const char *line) {
  float value;
  char name[RESULT_NAME];
  return sscanf(line, "%f %39[^\n]", &value, name) == 2 &&
         results_add(r, name, value);
}

bool results_load(results_t *r, const char *path) {
  char line[LINE];
  FILE *f = fopen(path, "r");
  bool ok = f != NULL;
  for (r->count = 0; ok && fgets(line, sizeof(line), f) != NULL;)
    ok = read_line(r, line);
  return f != NULL && fclose(f) == 0 && ok && r->count > 0;
}

/**
 * @brief Judge a difference
 *
 * @param more how much larger the value is than before
 * @param limit difference that may be chance
 * @return verdict
 */
static verdict_t judge(float more, float limit) {
  if (fabsf(more) <= limit)
    return VERDICT_SAME;
  return more > 0.0f ? VERDICT_WORSE : VERDICT_BETTER;
}

verdict_t review(const results_t *before, const result_t *now, float noise) {
  const result_t *old = results_find(before, now->name);
  if (old == NULL)
    return VERDICT_NEW;
  return judge(now->value - old->value, old->value * noise / 100.0f);
}

const char *verdict_name(verdict_t v) {
  static const char *const NAMES[] = {"same", "better", "WORSE", "new"};
  return NAMES[v];
}
