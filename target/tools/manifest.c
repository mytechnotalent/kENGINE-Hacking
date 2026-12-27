/**
 * @file manifest.c
 * @brief Writes or checks the list of all files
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

#include "manifest.h"
#include "raylib.h"
#include <stdlib.h>
#include <string.h>

// Endings of the files that belong to the game.
#define ENDINGS ".png;.ogg;.json;.cfg"

/**
 * @brief Order for qsort: by the alphabet, so that the list is always the same
 *
 * @param a first path
 * @param b second path
 * @return negative when a comes first
 */
static int by_name(const void *a, const void *b) {
  return strcmp(*(char *const *)a, *(char *const *)b);
}

/**
 * @brief Measure every file below the folder assets
 *
 * @param m list
 * @return true when all files fit
 */
static bool collect(manifest_t *m) {
  FilePathList l = LoadDirectoryFilesEx("assets", ENDINGS, true);
  bool ok = l.count > 0;
  qsort(l.paths, l.count, sizeof(l.paths[0]), by_name);
  for (unsigned i = 0; i < l.count; ++i)
    ok = manifest_add(m, ".", l.paths[i]) && ok;
  return UnloadDirectoryFiles(l), ok;
}

/**
 * @brief Write a new list
 *
 * @param none
 * @return 0 on success
 */
static int write_list(void) {
  static manifest_t m;
  bool ok = collect(&m) && manifest_save(&m, MANIFEST_FILE);
  return printf("%s: %d files\n", ok ? "written" : "FAILED", m.count), !ok;
}

/**
 * @brief Check the files of a folder, or write the list
 *
 * @param argc number of words
 * @param argv "write", or the folder to check, "." without a word
 * @return 0 on success and when every file is good
 */
int main(int argc, char **argv) {
  SetTraceLogLevel(LOG_WARNING);
  const char *root = argc > 1 ? argv[1] : ".";
  if (strcmp(root, "write") == 0)
    return write_list();
  bool ok = manifest_ready(root, stdout);
  return puts(ok ? "every file is there" : "files are not right"), !ok;
}
