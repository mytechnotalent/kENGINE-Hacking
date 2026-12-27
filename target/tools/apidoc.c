/**
 * @file apidoc.c
 * @brief Writes the reference of the library from its headers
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

#include "apidoc.h"
#include "raylib.h"

// Words at the top of the reference.
#define TOP                                                                    \
  "# The library behind kENGINE\n\nThis file is written by `make reference` "  \
  "from the comments in the headers.\nDo not change it by hand.\n\n"
// Numbers at the bottom.
#define NUMBERS "%d functions, %d types, %d macros"

/**
 * @brief Add one header to the reference
 *
 * @param path header
 * @param f open file for the reference
 * @param count numbers of things so far
 * @return number of complaints
 */
static int add_header(const char *path, FILE *f, int *count) {
  char *text = LoadFileText(path);
  int bad = 1;
  if (text != NULL)
    bad = apidoc_header(GetFileName(path), text, f, stderr, count);
  return UnloadFileText(text), bad;
}

/**
 * @brief Write the whole reference
 *
 * @param f open file
 * @param paths headers, the last one is NULL
 * @return number of complaints
 */
static int add_all(FILE *f, char **paths) {
  int bad = 0, c[3] = {0};
  for (fputs(TOP, f); *paths != NULL; ++paths)
    bad += add_header(*paths, f, c);
  fprintf(f, "In all: " NUMBERS ".\n", c[0], c[1], c[2]);
  printf("reference: " NUMBERS ", %d complaints\n", c[0], c[1], c[2], bad);
  return bad;
}

/**
 * @brief Write the reference
 *
 * @param argc number of words on the command line
 * @param argv program, file to write, headers
 * @return 0 when every comment is complete
 */
int main(int argc, char **argv) {
  SetTraceLogLevel(LOG_WARNING);
  FILE *f = argc > 2 ? fopen(argv[1], "wb") : NULL;
  if (f == NULL)
    return fprintf(stderr, "use: apidoc reference.md header.h ...\n"), 2;
  int bad = add_all(f, argv + 2);
  return fclose(f) == 0 && bad == 0 ? 0 : 1;
}
