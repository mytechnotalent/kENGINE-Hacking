/**
 * @file settings.c
 * @brief The options of the game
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

#include "settings.h"
#include <stdio.h>
#include <string.h>

const option_def_t OPTIONS[OPT_COUNT] = {
    {"volume", 0, 10, 7},
    {"sensitivity", 1, 20, 8},
    {"view", 10, 20, 14},
    {"fullscreen", 0, 1, 0},
};

void settings_reset(settings_t *s) {
  for (int i = 0; i < OPT_COUNT; ++i)
    s->value[i] = OPTIONS[i].start;
}

/**
 * @brief Set an option, limited to its range
 *
 * @param s settings
 * @param o option
 * @param v wanted value
 * @return none
 */
static void set(settings_t *s, int o, long v) {
  v = v < OPTIONS[o].min ? OPTIONS[o].min : v;
  s->value[o] = (int)(v > OPTIONS[o].max ? OPTIONS[o].max : v);
}

void settings_change(settings_t *s, option_t o, int steps) {
  set(s, o, (long)s->value[o] + steps);
}

bool settings_save(const settings_t *s, const char *path) {
  FILE *f = fopen(path, "w");
  for (int i = 0; f != NULL && i < OPT_COUNT; ++i)
    fprintf(f, "%s %d\n", OPTIONS[i].name, s->value[i]);
  bool ok = f != NULL && ferror(f) == 0;
  return f != NULL && fclose(f) == 0 && ok;
}

/**
 * @brief Apply one line of the file
 *
 * @param s settings
 * @param line text such as "volume 7"
 * @return none
 */
static void apply(settings_t *s, const char *line) {
  char name[16];
  int v, words = sscanf(line, "%15s %6d", name, &v);
  for (int i = 0; words == 2 && i < OPT_COUNT; ++i)
    if (strcmp(name, OPTIONS[i].name) == 0)
      set(s, i, v);
}

bool settings_load(settings_t *s, const char *path) {
  char line[64];
  FILE *f = fopen(path, "r");
  while (f != NULL && fgets(line, sizeof(line), f) != NULL)
    apply(s, line);
  return f != NULL && fclose(f) == 0;
}
