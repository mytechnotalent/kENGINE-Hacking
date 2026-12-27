/**
 * @file icns.h
 * @brief Header for reading the list of pictures in an icon file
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

#ifndef ICNS_H
#define ICNS_H

#include <stdbool.h>
#include <stddef.h>

// Most pictures in one icon file that we list.
#define ICNS_MAX 16

/**
 * @brief One picture in an icon file
 */
typedef struct {
  char type[5]; // Four letters such as "ic07", and the end of the text.
  int pixels;   // Width and height, 0 for an entry that is no picture.
  size_t bytes; // Size of the entry with its 8 bytes in front.
} icon_t;

/**
 * @brief Width of the picture behind a type
 *
 * @param type four letters
 * @return pixels, 0 for a type that is no picture
 */
int icns_pixels(const char *type);

/**
 * @brief List the pictures in an icon file
 *
 * @param b the whole file
 * @param n number of bytes
 * @param out receives the pictures
 * @param max room in out
 * @return number of pictures, -1 for a damaged file
 */
int icns_read(const unsigned char *b, size_t n, icon_t *out, int max);

/**
 * @brief Whether every size from 16 to 1024 pixels is there
 *
 * @param icons pictures
 * @param count number of pictures
 * @return true when no size is missing
 */
bool icns_complete(const icon_t *icons, int count);

#endif // ICNS_H
