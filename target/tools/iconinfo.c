/**
 * @file iconinfo.c
 * @brief List the pictures in the icon of the game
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

#include "icns.h"
#include "raylib.h"
#include <stdio.h>

// The icon that make icon builds.
#define ICON "build/kENGINE.icns"

/**
 * @brief Print one line for every picture
 *
 * @param icons pictures
 * @param count number of pictures
 * @return none
 */
static void print(const icon_t *icons, int count) {
  for (int i = 0; i < count; ++i)
    printf("%s  %4d pixels  %7zu bytes\n", icons[i].type, icons[i].pixels,
           icons[i].bytes);
}

/**
 * @brief Read the icon
 *
 * @param icons receives the pictures, room for ICNS_MAX
 * @return number of pictures, -1 when the file is missing or damaged
 */
static int load(icon_t *icons) {
  int size = 0;
  unsigned char *b = LoadFileData(ICON, &size);
  int count = b == NULL ? -1 : icns_read(b, (size_t)size, icons, ICNS_MAX);
  UnloadFileData(b);
  return count;
}

/**
 * @brief List the pictures and say whether a size is missing
 *
 * @param none
 * @return 0 when the icon is complete, 1 otherwise
 */
int main(void) {
  icon_t icons[ICNS_MAX];
  SetTraceLogLevel(LOG_NONE);
  int count = load(icons);
  bool ok = icns_complete(icons, count);
  print(icons, count), puts(ok ? "icon: ok" : "icon: FAILED");
  return ok ? 0 : 1;
}
