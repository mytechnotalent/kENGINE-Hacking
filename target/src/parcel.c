/**
 * @file parcel.c
 * @brief The name and the checksum of a release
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
#include "version.h"
#include <stdio.h>
#include <string.h>

bool parcel_name(char *out, size_t size, const char *system,
                 const char *machine) {
  int n =
      snprintf(out, size, "kENGINE-%s-%s-%s", VERSION_TEXT, system, machine);
  return n > 0 && (size_t)n < size;
}

/**
 * @brief Write a checksum as hexadecimal characters
 *
 * @param part eight numbers of 32 bits
 * @param out receives 64 characters, room for PARCEL_HASH
 * @return none
 */
static void write_hex(const unsigned int *part, char *out) {
  for (int i = 0; i < 8; ++i)
    snprintf(out + 8 * i, 9, "%08x", part[i]);
}

bool parcel_hash(const char *path, char *out) {
  int size = 0;
  unsigned char *bytes = LoadFileData(path, &size);
  bool ok = bytes != NULL;
  if (ok)
    write_hex(ComputeSHA256(bytes, size), out);
  return UnloadFileData(bytes), ok;
}

bool parcel_check(const char *path) {
  char hash[PARCEL_HASH];
  char *line = LoadFileText(TextFormat("%s.sha256", path));
  bool ok = line != NULL && parcel_hash(path, hash) &&
            strcmp(line, TextFormat("%s  %s\n", hash, GetFileName(path))) == 0;
  UnloadFileText(line);
  return ok;
}
