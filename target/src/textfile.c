/**
 * @file textfile.c
 * @brief Bounded file and string helpers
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

#include "textfile.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

int file_read(const char *path, char *buf, int cap) {
  FILE *f = cap > 0 ? fopen(path, "rb") : NULL;
  if (!f)
    return -1;
  int n = (int)fread(buf, 1, (size_t)cap - 1, f);
  buf[n] = '\0', fclose(f);
  return n;
}

bool file_write(const char *path, const char *text) {
  FILE *f = fopen(path, "wb");
  if (!f)
    return false;
  size_t n = strlen(text);
  bool ok = fwrite(text, 1, n, f) == n;
  return fclose(f) == 0 && ok;
}

/**
 * @brief Trim leading whitespace in place
 *
 * @param s mutable string
 * @return none
 */
static void trim_left(char *s) {
  int n = 0;
  while (isspace((unsigned char)s[n]))
    ++n;
  if (n > 0)
    memmove(s, s + n, strlen(s + n) + 1);
}

void text_trim(char *s) {
  int len = (int)strlen(s);
  while (len > 0 && isspace((unsigned char)s[len - 1]))
    s[--len] = '\0';
  trim_left(s);
}

/**
 * @brief Cut one line and prepare the next
 *
 * @param p start of the line
 * @return start of the next line, or NULL at the end
 */
static char *cut_line(char *p) {
  char *end = strchr(p, '\n');
  if (end)
    *end = '\0';
  text_trim(p);
  return end ? end + 1 : NULL;
}

int text_lines(char *text, char **lines, int max) {
  int n = 0;
  char *p = text;
  while (n < max && p && *p)
    lines[n++] = p, p = cut_line(p);
  return n;
}
