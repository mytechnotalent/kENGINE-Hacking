/**
 * @file relnotes.c
 * @brief Turn the changes into release notes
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

#include "notes.h"
#include "version.h"
#include <string.h>

// The changes, and the notes made from them.
#define CHANGES_FILE "changes.txt"
#define NOTES_FILE "build/RELEASE_NOTES.md"

/**
 * @brief Write the notes to the screen and to a file
 *
 * @param n notes
 * @return 0 on success, 1 when the file cannot be written
 */
static int publish(const notes_t *n) {
  FILE *f = fopen(NOTES_FILE, "w");
  if (f == NULL)
    return 1;
  notes_print(n, stdout), notes_print(n, f);
  return fclose(f) == 0 ? 0 : 1;
}

/**
 * @brief Whether the newest notes are for this version, and say so if not
 *
 * @param n notes
 * @return true when both agree
 */
static bool current(const notes_t *n) {
  bool ok = strcmp(n->versions[0], VERSION_TEXT) == 0;
  if (!ok)
    printf("Notes for %s, game is %s\n", n->versions[0], VERSION_TEXT);
  return ok;
}

/**
 * @brief Make the release notes when they fit the version of the game
 *
 * @param none
 * @return 0 on success, 1 when a line is wrong or the version differs
 */
int main(void) {
  static notes_t n;
  if (notes_load(&n, CHANGES_FILE))
    return current(&n) ? publish(&n) : 1;
  printf("%s: line %d makes no sense\n", CHANGES_FILE, n.bad_line);
  return 1;
}
