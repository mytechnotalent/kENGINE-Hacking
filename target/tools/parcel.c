/**
 * @file parcel.c
 * @brief Name a release, or check the checksum of one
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

#include "parcel.h"
#include "raylib.h"
#include <stdio.h>
#include <string.h>

/**
 * @brief Print the name of a release
 *
 * @param system system it runs on
 * @param machine kind of processor
 * @return 0 on success, 1 when the name is too long
 */
static int name(const char *system, const char *machine) {
  char text[128];
  bool ok = parcel_name(text, sizeof(text), system, machine);
  return ok ? puts(text), 0 : 1;
}

/**
 * @brief Compare a release with its checksum
 *
 * @param path file
 * @return 0 when both agree, 1 otherwise
 */
static int check(const char *path) {
  bool ok = parcel_check(path);
  puts(ok ? "checksum: ok" : "checksum: FAILED");
  return ok ? 0 : 1;
}

/**
 * @brief Run "parcel name macos arm64" or "parcel check file.zip"
 *
 * @param argc number of words
 * @param argv words
 * @return 0 on success, 1 on failure, 2 when the words make no sense
 */
int main(int argc, char **argv) {
  SetTraceLogLevel(LOG_NONE);
  if (argc == 4 && strcmp(argv[1], "name") == 0)
    return name(argv[2], argv[3]);
  if (argc == 3 && strcmp(argv[1], "check") == 0)
    return check(argv[2]);
  return puts("usage: parcel name SYSTEM MACHINE, or parcel check FILE"), 2;
}
