/**
 * @file libs.c
 * @brief Finds libraries that other computers do not have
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

#include "libs.h"
#include <string.h>

// Longest library name we read.
#define NAME_MAX_LEN 1023

bool libs_system(const char *path) {
  return strncmp(path, "/usr/lib/", 9) == 0 ||
         strncmp(path, "/System/Library/", 16) == 0;
}

/**
 * @brief Take the name of a library out of one line
 *
 * Lines about a library begin with a tab. Other lines name the program.
 *
 * @param line line of otool -L
 * @param name receives the name, room for NAME_MAX_LEN + 1 characters
 * @return true when the line is about a library
 */
static bool library(const char *line, char *name) {
  return line[0] == '\t' && sscanf(line, " %1023[^(\n]", name) == 1;
}

int libs_foreign(FILE *in, FILE *out) {
  char line[NAME_MAX_LEN + 1], name[NAME_MAX_LEN + 1];
  int all = 0, foreign = 0;
  while (fgets(line, sizeof(line), in) != NULL)
    if (library(line, name) && ++all > 0 && !libs_system(name))
      ++foreign, fprintf(out, "not part of macOS: %s\n", name);
  return all == 0 ? -1 : foreign;
}
